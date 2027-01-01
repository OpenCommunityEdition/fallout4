#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <string.h>
#include "Setting.h"

// @f4 0x1402d1600
// TESFile::GetChunkDataStructStream<OLD_Data>   tesfile.h:638
namespace f4m_1402d1610 {
namespace BSStreamer {
class ScrapAllocator {
public:
    explicit ScrapAllocator(unsigned int length) : size(length) { Allocate(); }
    ~ScrapAllocator() { Free(); }
    unsigned char* GetBuffer() const { return buffer; }
    unsigned int GetSize() const { return size; }

protected:
    void Allocate();
    void Free();

private:
    unsigned char* buffer;
    unsigned int size;
};

template <class Allocator> class BaseT : public Allocator {
public:
    explicit BaseT(unsigned int length) : Allocator(length), cursor(this->GetBuffer()) {}
    void SetVersion(unsigned short streamVersion) { version = streamVersion; }

    const BaseT& operator>>(unsigned int& value) const {
        unsigned char* bytes = reinterpret_cast<unsigned char*>(&value);
        bytes[0] = *cursor++;
        bytes[1] = *cursor++;
        bytes[2] = *cursor++;
        bytes[3] = *cursor++;
        return *this;
    }

private:
    mutable unsigned char* cursor;
    unsigned short version;
};
}

struct OLD_Data {
    unsigned int firstValue;
    uint64_t secondValue;
};

class TESFile {
    char fileState[0x2b0];
    unsigned short formVersion;
    char chunkHeader[6];
    unsigned int chunkSize;

public:
    bool GetChunkData(void* data, unsigned int size);
    template <class T> bool GetChunkDataStructStream(T& output);
};

// src: PC_PDB_2019 0x1402d1610
template <> bool TESFile::GetChunkDataStructStream<OLD_Data>(OLD_Data& output) {
    BSStreamer::BaseT<BSStreamer::ScrapAllocator> stream(chunkSize);
    stream.SetVersion(formVersion);
    const bool read = GetChunkData(stream.GetBuffer(), stream.GetSize());
    if (read) {
        unsigned int first = 0;
        unsigned int second = 0;
        stream >> first >> second;
        output.firstValue = first;
        output.secondValue = second;
    }
    return read;
}
}   // namespace f4m_1402d1610

// @f4 0x142b62540
// `anonymous namespace'::`dynamic atexit destructor for 'sDamageTypeFactory''
namespace f4m_142b62550 {
// Destroys the global ConcreteFormFactory<BGSDamageType, 12>: clears the factory slot of form type 12 (0xc), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b62550 {
public:
    virtual ~FormFactoryBase_142b62550() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class BGSDamageType;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b62550 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The global factory for BGSDamageType (form type 12).
extern ConcreteFormFactory<BGSDamageType, 12> sDamageTypeFactory_f;

// Destroys the global factory at shutdown.
void destroy_sDamageTypeFactory()
{
    sDamageTypeFactory_f.ConcreteFormFactory<BGSDamageType, 12>::~ConcreteFormFactory();
}
}   // namespace f4m_142b62550
