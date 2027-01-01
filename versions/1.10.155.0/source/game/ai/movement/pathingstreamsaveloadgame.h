#pragma once
#include "bscore/bsscraparray.h"
#include "bscore/bsttuple.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/bspathingsolution.h"
#include "bspathfinding/bspathingstream.h"
#include "bspathfinding/bstpathingfactory.h"
#include "bspathfinding/bstpathingsmartpointermap.h"
#include "bspathfinding/imovementselectidle.h"

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class BSFixedString;
class BSPathingRequest;
class BSPathingSolution;
class BSPathingStreamRead;
class BSPathingStreamWrite;
class BSScrapArrayAllocator;
class IMovementPlayIdleResult;
class PathingStreamLoadGame;
class PathingStreamSaveGame;
struct IMovementPlayIdleResultDummyFactory;
struct PathingStreamScrapMaps;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

struct IMovementPlayIdleResultDummyFactory {
    static bool Read(BSPathingStreamRead &, BSTSmartPointer<IMovementPlayIdleResult, BSTSmartPointerIntrusiveRefCount> &) { return true; }
    static bool Write(BSPathingStreamWrite &, const BSTSmartPointer<IMovementPlayIdleResult, BSTSmartPointerIntrusiveRefCount> &) {
        return true;
    }
};

struct PathingStreamScrapMaps {
    PathingStreamScrapMaps() { { pInstance = this; } }
    ~PathingStreamScrapMaps() { pInstance = 0; }
    static PathingStreamScrapMaps &QInstance() { return *pInstance; }
    static bool QInitialized() { return pInstance != 0; }
private:
    static __declspec(thread) PathingStreamScrapMaps *pInstance;
public:
    BSTPathingSmartPointerMap<BSPathingRequest, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>, BSScrapArrayAllocator> PathingRequestMap;  // 0x0
    BSTPathingSmartPointerMap<BSPathingSolution, BSTSmartPointerPathingFactoryManager<BSPathingSolution, 64>, BSScrapArrayAllocator> PathingSolutionMap;  // 0x20
    BSTPathingSmartPointerMap<IMovementPlayIdleResult, IMovementPlayIdleResultDummyFactory, BSScrapArrayAllocator> PlayIdleResultMap;  // 0x40
};

struct PathingStreamLoadGameScrapMaps : public PathingStreamScrapMaps {
};

struct PathingStreamSaveGameScrapMaps : public PathingStreamScrapMaps {
};

class PathingStreamLoadGame : public BSPathingStreamRead {
    PathingStreamLoadGame(const PathingStreamLoadGame & apBuffer);
public:
    PathingStreamLoadGame(BGSLoadGameBuffer * apBuffer);
    virtual ~PathingStreamLoadGame();
    virtual unsigned int GetType() const;
    static unsigned int GetClassType();
    BGSLoadGameBuffer * QBuffer() const { return apLoadGameBuffer; }
    virtual unsigned int GetStaticDataVersionNumber() const;
    virtual unsigned int GetDynamicDataVersionNumber() const;
private:
    virtual bool DoRead(BSFixedString & arRetInt);
    virtual bool DoRead(float & arRetInt);
    virtual bool DoRead(unsigned __int64 & arRetInt);
    virtual bool DoRead(__int64 & arRetInt);
    virtual bool DoRead(unsigned int & arRetInt);
    virtual bool DoRead(int & arRetInt);
    virtual bool DoRead(unsigned short & arRetInt);
    virtual bool DoRead(short & arRetInt);
    virtual bool DoRead(unsigned char & arRetInt);
    virtual bool DoRead(char & arRetInt);
    virtual bool DoRead(bool & arRetInt);
    virtual bool DoReadNumericID(unsigned int & arRetID, bool & arbSavedNonNull);
    virtual bool DoReadNumericID(unsigned int & arRetID);
    virtual bool DoReadPathingRequest(BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> & aspRetRequest);
    virtual bool DoReadPathingSolution(BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> & aspRetSolution);
    virtual bool DoReadPlayIdleResult(BSTSmartPointer<IMovementPlayIdleResult, BSTSmartPointerIntrusiveRefCount> & aspRetPlayIdleResult);
    PathingStreamLoadGame & operator=(const PathingStreamLoadGame &);
    BGSLoadGameBuffer * apLoadGameBuffer;  // 0x8
};

class PathingStreamSaveGame : public BSPathingStreamWrite {
    PathingStreamSaveGame(const PathingStreamSaveGame & apBuffer);
public:
    PathingStreamSaveGame(BGSSaveGameBuffer * apBuffer);
    virtual ~PathingStreamSaveGame();
    virtual unsigned int GetType() const;
    static unsigned int GetClassType();
    BGSSaveGameBuffer * QBuffer() const { return apSaveGameBuffer; }
private:
    virtual bool DoWrite(const BSFixedString & aInt);
    virtual bool DoWrite(float aInt);
    virtual bool DoWrite(unsigned __int64 aInt);
    virtual bool DoWrite(__int64 aInt);
    virtual bool DoWrite(unsigned int aInt);
    virtual bool DoWrite(int aInt);
    virtual bool DoWrite(unsigned short aInt);
    virtual bool DoWrite(short aInt);
    virtual bool DoWrite(unsigned char aInt);
    virtual bool DoWrite(char aInt);
    virtual bool DoWrite(bool aInt);
    virtual bool DoWriteNumericID(unsigned int arRetID);
    virtual bool DoWritePathingRequest(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> & aspRequest);
    virtual bool DoWritePathingSolution(const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> & aspSolution);
    virtual bool DoWritePlayIdleResult(const BSTSmartPointer<IMovementPlayIdleResult, BSTSmartPointerIntrusiveRefCount> & aspPlayIdleResult);
    PathingStreamSaveGame & operator=(const PathingStreamSaveGame &);
    BGSSaveGameBuffer * apSaveGameBuffer;  // 0x8
};
