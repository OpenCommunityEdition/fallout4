#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/uniqueptr.h"
#include "sdk/sdkenums.h"

namespace bnet { namespace Encryptor { class EncryptionResult; struct ConstRawBuffer; struct OwningBuffer; struct RawBuffer; }}

namespace bnet {

namespace Encryptor {

struct RawBuffer {
    RawBuffer(void *, unsigned __int64);
    void * Buffer;  // 0x0
    unsigned __int64 BufferSize;  // 0x8
};

struct ConstRawBuffer {
    ConstRawBuffer(bnet::Encryptor::RawBuffer);
    ConstRawBuffer(const void *, unsigned __int64);
    const void * Buffer;  // 0x0
    unsigned __int64 BufferSize;  // 0x8
};

struct OwningBuffer {
private:
    OwningBuffer(const bnet::Encryptor::OwningBuffer &);
public:
    OwningBuffer(bnet::Encryptor::OwningBuffer &&);
    OwningBuffer(bnet::UniquePtr<unsigned char>, unsigned __int64);
private:
    bnet::Encryptor::OwningBuffer & operator=(const bnet::Encryptor::OwningBuffer &);
public:
    bnet::Encryptor::OwningBuffer & operator=(bnet::Encryptor::OwningBuffer &&);
    bnet::Encryptor::ConstRawBuffer GetRawBuffer() const;
    bnet::Encryptor::RawBuffer GetRawBuffer();
private:
    bnet::UniquePtr<unsigned char> m_buffer;  // 0x0
    unsigned __int64 m_bufferSize;  // 0x10
};

class EncryptionResult {
    EncryptionResult(const bnet::Encryptor::EncryptionResult &);
public:
    EncryptionResult(bnet::Encryptor::EncryptionResult &&);
    EncryptionResult(bnet::Encryptor::Error, bnet::Encryptor::OwningBuffer);
private:
    bnet::Encryptor::EncryptionResult & operator=(const bnet::Encryptor::EncryptionResult &);
public:
    bnet::Encryptor::EncryptionResult & operator=(bnet::Encryptor::EncryptionResult &&);
    bnet::Encryptor::Error GetError() const;
    bnet::Encryptor::ConstRawBuffer GetInitializationVector() const;
    bnet::Encryptor::OwningBuffer AcquireInitializationVector();
private:
    bnet::Encryptor::Error m_result;  // 0x0
    bnet::Encryptor::OwningBuffer m_buffer;  // 0x8
};

}  // namespace Encryptor

}  // namespace bnet
