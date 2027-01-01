#pragma once
#include <iosfwd>
#include <windows.h>
#include <xmemory0>
#include <xstring>
#include "bscore/bscriticalsection.h"
#include "bscore/bseventflags.h"
#include "bssystem/bssystemfile.h"
#include "bssystem/bssystemfilestreamer.h"
#include "bssystem/bstbtreefile.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nisystem/nifile.h"

class BSFile;
class BSFixedStringCS;
class BSFixedStringWCS;
struct IOSIZE;
template <class T, int U, template <class, int> class V> class BSStringT;
template <class T, int U> class DynamicMemoryManagementPol;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

struct IOSIZE {
    IOSIZE(unsigned int);
    operator unsigned int() const;
    unsigned int iSize;
};

class BSFile : public NiFile {
public:
    class PageCache : public BSIntrusiveRefCounted {
    public:
        class PhysReadType : public BSSystemFileAsyncFunctor {
        public:
            PhysReadType();
            virtual ~PhysReadType();
            unsigned __int64 QTransferred() const;
        private:
            virtual void operator()(BSSystemFile::ErrorCode, unsigned __int64);
            unsigned __int64 Transferred;
        };
        struct ReadState {
            unsigned __int64 TotalBytes;
            unsigned __int64 FilePage;
            volatile unsigned int Tag;
            unsigned int TagValue;
        };
        typedef BSBTreeFile::PageCache<16> PageCacheType;
    private:
        PageCache(const PageCache &aPageCount);
    public:
        PageCache(unsigned int aPageCount);
        ~PageCache();
        BSSystemFile::ErrorCode ReadAt(BSSystemFile &aFile, unsigned char aBasePageOffset, void *apBuffer, unsigned __int64 aSize, unsigned __int64 aOffset, unsigned __int64 &arRead);
        void PrefetchAt(BSSystemFile &aFile, unsigned char aBasePageOffset, const BSSystemFileStreamer::ID &arID, unsigned __int64 aSize, unsigned __int64 aOffset, unsigned int aPriority);
    private:
        PageCache &operator=(const PageCache &);
    public:
        static const unsigned int PageBitsC;
        static const unsigned int PageSizeC;
    private:
        PhysReadType PhysRead;
        BSCriticalSection Prot;
        BSEventFlag ReadFinishedEvent;
        const unsigned int PageCount;
        void *pPageRoot;
        char *pMemoryRoot;
        BSBTreeFile::PageCache<16> Cache;
        ReadState *pReadStateA;
    };
    typedef BSTSmartPointer<PageCache, BSTSmartPointerIntrusiveRefCount> PageCacheSmartPtr;
    virtual bool Open(bool, bool);
    virtual bool OpenByFilePointer(BSSystemFile *apFile);
    virtual unsigned __int64 GetSize();
    virtual unsigned __int64 ReadString(BSStringT<wchar_t, -1, DynamicMemoryManagementPol> &arString, unsigned __int64 auiMaxLength);
    virtual unsigned __int64 ReadString(BSStringT<char, -1, DynamicMemoryManagementPol> &arString, unsigned __int64 auiMaxLength);
    virtual unsigned __int64 GetLine(char *pBuffer, unsigned __int64 uiMaxBytes, wchar_t cMark);
    virtual unsigned __int64 WriteString(const BSStringT<wchar_t, -1, DynamicMemoryManagementPol> &arString, bool abBinary);
    virtual unsigned __int64 WriteString(const BSStringT<char, -1, DynamicMemoryManagementPol> &arString, bool abBinary);
    virtual bool Exist();
protected:
    BSFile();
public:
    BSFile(const char *apName, NiFile::OpenMode aeMode, unsigned __int64 auiBufferSize, bool abTextMode);
    virtual ~BSFile();
    void EnableReadThroughStreamer(bool abEnable, unsigned int auiPriority);
    BSSystemFile *File();
    const BSSystemFile *File() const;
    const char *FileName() const { return pFileName; }
    _SYSTEMTIME GetLastSaveTime();
    void Close();
    bool ChangeBufferSize(unsigned __int64 auiNewSize);
    bool AddAuxBuffer(unsigned int aiMinIndex, unsigned int aiMaxIndex);
    void RemoveAuxBuffer();
    void CopyAuxBufferInfo(BSFile *);
    void ClearAuxBufferInfo();
    static BSFile *GetFile(const char *, NiFile::OpenMode, unsigned int);
    unsigned __int64 WriteString(const BSFixedStringCS &arString, bool abBinary);
    unsigned __int64 WriteString(const BSFixedStringWCS &arString, bool abBinary);
    virtual void Seek(__int64 aiOffset, int aiWhence);
    virtual unsigned __int64 GetFileSize() const;
    bool Flush() { return NiFile::Flush(); }
private:
    virtual unsigned __int64 DoRead(void *apBuffer, unsigned __int64 auiBytes);
    virtual unsigned __int64 DoWrite(const void *apBuffer, unsigned __int64 auiBytes);
public:
    bool Prefetch(unsigned __int64 aiOffset, unsigned __int64 aiSize, unsigned int auiPriority);
    bool FileIsGood() { return m_bGood; }
    unsigned __int64 Tell() { return iAuxTrueFilePos != -1 ? iAuxTrueFilePos : uiTrueFilePos; }
    unsigned __int64 QTrueFilePos() { return uiTrueFilePos; }
    void SetTrueFilePos(unsigned __int64 aiVal) { uiTrueFilePos = aiVal; }
    char *QBuffer();
    unsigned __int64 QBufferSize();
    unsigned __int64 QBufferReadSize() { return m_uiBufferReadSize; }
    unsigned __int64 QReadPos();
    void SetArraySize(unsigned __int64);
    unsigned __int64 QResult();
    unsigned __int64 FileSize() { return uiFileSize; }
    void SetFileSize(unsigned __int64);
    void CalculateFileSize() { GetSize(); }
    BSFile &operator<<(unsigned int *arVal);
    BSFile &operator<<(int *arVal);
    BSFile &operator<<(unsigned short *arVal);
    BSFile &operator<<(short *arVal);
    BSFile &operator<<(unsigned char *arVal);
    BSFile &operator<<(char *arVal);
    BSFile &operator<<(const IOSIZE &arVal);
    BSFile &operator<<(const BSStringT<char, -1, DynamicMemoryManagementPol> &arVal);
    BSFile &operator<<(const BSStringT<wchar_t, -1, DynamicMemoryManagementPol> &arVal);
    BSFile &operator<<(const std::basic_string<char, std::char_traits<char>, std::allocator<char> > &arVal);
    BSFile &operator<<(const unsigned char *arVal);
    BSFile &operator<<(const char *arVal) {
        uiResult = Write(arVal, static_cast<unsigned int>(strlen(arVal)));
        return *this;
    }
    BSFile &operator<<(const double &arVal);
    BSFile &operator<<(const float &arVal) {
        uiResult = Write(&arVal, sizeof(arVal));
        return *this;
    }
    BSFile &operator<<(const unsigned int &arVal) {
        uiResult = Write(&arVal, sizeof(arVal));
        return *this;
    }
    BSFile &operator<<(const int &arVal);
    BSFile &operator<<(const unsigned short &arVal);
    BSFile &operator<<(const short &arVal);
    BSFile &operator<<(const unsigned char &arVal);
    BSFile &operator<<(const char &arVal);
    BSFile &operator>>(unsigned int *arVal);
    BSFile &operator>>(int *arVal);
    BSFile &operator>>(unsigned short *arVal);
    BSFile &operator>>(short *arVal);
    BSFile &operator>>(unsigned char *arVal);
    BSFile &operator>>(char *arVal);
    BSFile &operator>>(const IOSIZE &arVal);
    BSFile &operator>>(BSStringT<char, -1, DynamicMemoryManagementPol> &arVal);
    BSFile &operator>>(BSStringT<wchar_t, -1, DynamicMemoryManagementPol> &arVal);
    BSFile &operator>>(double &arVal);
    BSFile &operator>>(float &arVal);
    BSFile &operator>>(unsigned int &arVal) {
        uiResult = Read(&arVal, sizeof(arVal));
        return *this;
    }
    BSFile &operator>>(int &arVal);
    BSFile &operator>>(unsigned short &arVal);
    BSFile &operator>>(short &arVal);
    BSFile &operator>>(unsigned char &arVal);
    BSFile &operator>>(char &arVal);
    bool FilePointerIsValid();
    void SetPageCache(const BSTSmartPointer<PageCache, BSTSmartPointerIntrusiveRefCount> &aspPageCache, unsigned char aBasePageOffset);
    unsigned char QBasePageOffset() const;
    bool QHasExtraFeatures() const;
protected:
    void InvalidateFilePointer();
    unsigned __int64 ReadUsingExtraFeatures(void *pBuffer, unsigned __int64 uiBytes);
    void CheckIsGood();
    void AllocateBuffer(unsigned __int64 auiNewSize);
    void FreeBuffer();
public:
#ifdef BETAVERSION
    static unsigned int iCount;
#endif
    bool bUseAuxBuffer;
    char *m_pAuxBuffer;
    int iAuxTrueFilePos;
    unsigned int iAuxBufferMinIndex;
    unsigned int iAuxBufferMaxIndex;
protected:
    char pFileName[260];
    unsigned __int64 uiResult;
    unsigned __int64 uiIOSize;
    unsigned __int64 uiTrueFilePos;
    unsigned __int64 uiFileSize;
    bool bVirtualAlloc;
    BSTSmartPointer<PageCache, BSTSmartPointerIntrusiveRefCount> spPageCache;
    BSSystemFileStreamer::ID PathID;
    unsigned int uiStreamerPriority;
    unsigned char BasePageOffset;
    bool bReadThroughStreamer;
};
