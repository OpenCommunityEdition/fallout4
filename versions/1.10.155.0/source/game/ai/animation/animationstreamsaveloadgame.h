#pragma once
#include "bsanimation/bsanimationstream.h"

class AnimationStreamLoadGame;
class AnimationStreamSaveGame;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class BSFixedString;
class hkQsTransformf;
class hkQuaternionf;
class hkVector4f;
struct SubgraphIdentifier;
namespace BSResource { struct ID; }

class AnimationStreamLoadGame : public IAnimationStreamRead {
    AnimationStreamLoadGame(const AnimationStreamLoadGame & arLoadBuffer);
public:
    AnimationStreamLoadGame(BGSLoadGameBuffer & arLoadBuffer) : apLoadGameBuffer(&arLoadBuffer) {}
    virtual ~AnimationStreamLoadGame();
private:
    AnimationStreamLoadGame & operator=(const AnimationStreamLoadGame &);
    virtual unsigned char DoGetVersion() const;
    virtual bool ReadImpl(SubgraphIdentifier & arString);
    virtual bool ReadImpl(hkQsTransformf & arString);
    virtual bool ReadImpl(hkQuaternionf & arString);
    virtual bool ReadImpl(hkVector4f & arString);
    virtual bool ReadImpl(BSResource::ID & arString);
    virtual bool ReadImpl(float & arString);
    virtual bool ReadImpl(bool & arString);
    virtual bool ReadImpl(unsigned char & arString);
    virtual bool ReadImpl(short & arString);
    virtual bool ReadImpl(unsigned short & arString);
    virtual bool ReadImpl(int & arString);
    virtual bool ReadImpl(unsigned int & arString);
    virtual bool ReadImpl(unsigned __int64 & arString);
    virtual bool ReadImpl(BSFixedString & arString);
    BGSLoadGameBuffer * apLoadGameBuffer;  // 0x8
};

class AnimationStreamSaveGame : public IAnimationStreamWrite {
    AnimationStreamSaveGame(const AnimationStreamSaveGame & arSaveBuffer);
public:
    AnimationStreamSaveGame(BGSSaveGameBuffer & arSaveBuffer) : apSaveGameBuffer(&arSaveBuffer) {}
    virtual ~AnimationStreamSaveGame();
private:
    AnimationStreamSaveGame & operator=(const AnimationStreamSaveGame &);
    virtual bool WriteImpl(const SubgraphIdentifier & apString);
    virtual bool WriteImpl(const hkQsTransformf & apString);
    virtual bool WriteImpl(const hkQuaternionf & apString);
    virtual bool WriteImpl(const hkVector4f & apString);
    virtual bool WriteImpl(const BSResource::ID & apString);
    virtual bool WriteImpl(const float & apString);
    virtual bool WriteImpl(const bool & apString);
    virtual bool WriteImpl(const unsigned char & apString);
    virtual bool WriteImpl(const short & apString);
    virtual bool WriteImpl(const unsigned short & apString);
    virtual bool WriteImpl(const int & apString);
    virtual bool WriteImpl(const unsigned int & apString);
    virtual bool WriteImpl(const unsigned __int64 & apString);
    virtual bool WriteImpl(const char * const & apString);
    BGSSaveGameBuffer * apSaveGameBuffer;  // 0x8
};
