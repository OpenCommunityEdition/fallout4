#include "f4_common.h"
#include <new>
#include <intrin.h>
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include "BSFixedString.h"

// @f4 0x1412d4600
// GameScript::DelayFunctor::Save   bgsgamescriptdelayfunctor.cpp:48
namespace f4m_1412d4610 {
struct Cursor_1412d4610
{
    uint8_t  unk00[0x10];
    uint8_t* position; // 0x10
};

// A save buffer: writes go straight into memory when it has a cursor, otherwise through the virtual writer.
struct Buffer_1412d4610
{
    virtual void     unk00();
    virtual void     unk01();
    virtual void     unk02();
    virtual void     unk03();
    virtual void     unk04();
    virtual uint32_t WriteBytes(uint32_t size, const void* data); // slot 5

    uint32_t BSStorage_PrepareStreamBuffer(uint32_t size); // reserves room; nonzero on failure

    template <class T>
    __forceinline uint32_t Write(T value)
    {
        if (direct && cursor)
        {
            uint32_t error = BSStorage_PrepareStreamBuffer(sizeof(T));
            if (error)
            {
                return error;
            }
            Cursor_1412d4610* target = cursor;
            *reinterpret_cast<T*>(target->position) = value;
            target->position += sizeof(T);
            return 0;
        }
        return WriteBytes(sizeof(T), &value);
    }

    uint64_t          unk08;
    Cursor_1412d4610* cursor; // 0x10
    bool              direct; // 0x18
};

struct Object_1412d4610
{
    virtual void    unk00();
    virtual void    unk01();
    virtual void    unk02();
    virtual void    unk03();
    virtual uint8_t GetType();                        // slot 4
    virtual bool    SaveData(Buffer_1412d4610* buffer); // slot 5

    bool GameScript_DelayFunctor_Save(Buffer_1412d4610* buffer);

    uint32_t unk08;
    uint32_t id; // 0x0C
};

// Writes the object's type byte and id, then its own data.
bool Object_1412d4610::GameScript_DelayFunctor_Save(Buffer_1412d4610* buffer)
{
    uint8_t type = GetType();
    if (type < 0x1F && !buffer->Write(type) && !buffer->Write(id) && SaveData(buffer))
    {
        return true;
    }
    return false;
}
}   // namespace f4m_1412d4610

// @f4 0x1412d4700
// GameScript::DelayFunctor::LoadAndCreate   bgsgamescriptdelayfunctor.cpp:70
namespace f4m_1412d4710 {
namespace BSStorageDefs
{
    enum ErrorCode { kSuccess };
}

class BSStorage
{
public:
    virtual ~BSStorage();
    virtual uint64_t GetSize() const;
    virtual uint64_t GetPosition() const;
    virtual BSStorageDefs::ErrorCode Seek(uint64_t position);
    virtual BSStorageDefs::ErrorCode Read(uint64_t size, unsigned char* destination) const;
};

class BSIntrusiveRefCounted
{
public:
    volatile long refCount;
};

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T> static void Detach(T* object)
    {
        if (_InterlockedDecrement(&object->refCount) == 0) {
            delete object;
        }
    }
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer
{
public:
    void reset()
    {
        T* old = pPtr;
        if (old) {
            pPtr = 0;
            RefCount::Detach(old);
        }
    }

    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

private:
    T* pPtr;
};

namespace GameScript
{
    class DelayFunctor : public BSIntrusiveRefCounted
    {
    public:
        virtual ~DelayFunctor();
        static bool LoadAndCreate(const BSStorage& aStorage, unsigned int aScriptSaveVersion,
            BSTSmartPointer<DelayFunctor>& arspNewFunctor, bool& arDataValid);

    private:
        bool Load(const BSStorage& aStorage, unsigned int aScriptSaveVersion, bool& arDataValid);
        unsigned int uiStackID;
    };

    class DelayFunctorFactory
    {
    public:
        virtual ~DelayFunctorFactory();
        virtual void Create(BSTSmartPointer<DelayFunctor>& arspNewFunctor) const;
    };
}

extern bool DAT_145adc900;
extern const GameScript::DelayFunctorFactory* DAT_145adc910[31];

namespace GameScript
{
    // src: PC_PDB_2019 0x1412d4710
    bool DelayFunctor::LoadAndCreate(const BSStorage& aStorage, unsigned int aScriptSaveVersion,
        BSTSmartPointer<DelayFunctor>& arspNewFunctor, bool& arDataValid)
    {
        arspNewFunctor.reset();
        unsigned char type;
        bool loaded = false;
        if (aStorage.Read(sizeof(type), &type) == BSStorageDefs::kSuccess && type < 31) {
            const DelayFunctorFactory* factory = 0;
            const int index = type;
            if (!DAT_145adc900) {
                memset(DAT_145adc910, 0, sizeof(DAT_145adc910));
                DAT_145adc900 = true;
            }
            if (index < 31) {
                factory = DAT_145adc910[index];
            }
            loaded = factory != 0;
            if (loaded) {
                factory->Create(arspNewFunctor);
                if (arspNewFunctor) {
                    loaded = arspNewFunctor->Load(aStorage, aScriptSaveVersion, arDataValid);
                }
            }
        }
        return loaded && arspNewFunctor;
    }
}
}   // namespace f4m_1412d4710

// @f4 0x1412d4810
// GameScript::DelayFunctor::Load   bgsgamescriptdelayfunctor.cpp:103
namespace f4m_1412d4820 {
class Stream_1412d4820
{
public:
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
    virtual int Read(uint32_t size, void* out);
};

class Object_1412d4820
{
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual bool Load(Stream_1412d4820* stream, uint32_t arg, void* extra);

    bool GameScript_DelayFunctor_Load(Stream_1412d4820* stream, uint32_t arg, void* extra);

    char pad08[4];
    uint32_t value;     // 0x0c
};

bool Object_1412d4820::GameScript_DelayFunctor_Load(Stream_1412d4820* stream, uint32_t arg, void* extra)
{
    uint32_t v;
    if (stream->Read(4, &v) == 0)
    {
        value = v;
        if (Load(stream, arg, extra))
            return true;
    }
    return false;
}
}   // namespace f4m_1412d4820

// @f4 0x1412d48b0
// GameScript::DelayFunctorFactory::GetFactory   bgsgamescriptdelayfunctor.cpp:122
namespace f4m_1412d48c0 {
extern "C" void* memset_f(void* dest, int value, size_t size);
extern "C" char DAT_145adc900;
extern "C" void* DAT_145adc910;

extern "C" void* GameScript_DelayFunctorFactory_GetFactory(int index)
{
    if (DAT_145adc900 == 0) {
        memset_f(&DAT_145adc910, 0, 0xF8);
        DAT_145adc900 = 1;
    }
    if (index < 0x1F) {
        return (&DAT_145adc910)[index];
    }
    return nullptr;
}
}   // namespace f4m_1412d48c0

// @f4 0x1412d4910
// GameScript::DelayFunctorFactory::RegisterFactory   bgsgamescriptdelayfunctor.cpp:134
namespace f4m_1412d4920 {
extern "C" void* memset_f(void* dest, int value, size_t count);
extern "C" char DAT_145adc900;
extern "C" char DAT_145adc910;

extern "C" void GameScript_DelayFunctorFactory_RegisterFactory(int index, void* value)
{
    if (DAT_145adc900 == 0) {
        memset_f(&DAT_145adc910, 0, 0xF8);
        DAT_145adc900 = 1;
    }
    if (index < 0x1F) {
        reinterpret_cast<void**>(&DAT_145adc910)[index] = value;
    }
}
}   // namespace f4m_1412d4920

// @f4 0x1412d4970
// GameScript::DelayFunctorFactory::UnregisterFactory   bgsgamescriptdelayfunctor.cpp:146
namespace f4m_1412d4980 {
extern uint8_t DAT_145adc900;
extern void* DAT_145adc910[31];

void GameScript_DelayFunctorFactory_UnregisterFactory(int index)
{
    if (!DAT_145adc900)
    {
        memset(DAT_145adc910, 0, sizeof(DAT_145adc910));
        DAT_145adc900 = 1;
    }

    if (index < 0x1f)
        DAT_145adc910[index] = 0;
}
}   // namespace f4m_1412d4980
