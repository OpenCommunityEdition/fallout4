#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/uniqueptr.h"
#include "sdk/sdkenums.h"

namespace bnet { namespace Encryptor { class EncryptionResult; struct ConstRawBuffer; struct OwningBuffer; struct RawBuffer; }}

namespace bnet {

namespace Encryptor {

struct RawBuffer {
    RawBuffer(void *, unsigned __int64);
    void *Buffer;
    unsigned __int64 BufferSize;
};

struct ConstRawBuffer {
    ConstRawBuffer(Encryptor::RawBuffer);
    ConstRawBuffer(const void *, unsigned __int64);
    const void *Buffer;
    unsigned __int64 BufferSize;
};

struct OwningBuffer {
private:
    OwningBuffer(const Encryptor::OwningBuffer &);
public:
    OwningBuffer(Encryptor::OwningBuffer &&);
    OwningBuffer(UniquePtr<unsigned char>, unsigned __int64);
private:
    Encryptor::OwningBuffer &operator=(const Encryptor::OwningBuffer &);
public:
    Encryptor::OwningBuffer &operator=(Encryptor::OwningBuffer &&);
    Encryptor::ConstRawBuffer GetRawBuffer() const;
    Encryptor::RawBuffer GetRawBuffer();
private:
    UniquePtr<unsigned char> m_buffer;
    unsigned __int64 m_bufferSize;
};

class EncryptionResult {
    EncryptionResult(const Encryptor::EncryptionResult &);
public:
    EncryptionResult(Encryptor::EncryptionResult &&);
    EncryptionResult(Encryptor::Error, Encryptor::OwningBuffer);
private:
    Encryptor::EncryptionResult &operator=(const Encryptor::EncryptionResult &);
public:
    Encryptor::EncryptionResult &operator=(Encryptor::EncryptionResult &&);
    Encryptor::Error GetError() const;
    Encryptor::ConstRawBuffer GetInitializationVector() const;
    Encryptor::OwningBuffer AcquireInitializationVector();
private:
    Encryptor::Error m_result;
    Encryptor::OwningBuffer m_buffer;
};

}  // namespace Encryptor

}  // namespace bnet
