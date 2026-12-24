#ifndef ISOUNDSYSTEM_H
#define ISOUNDSYSTEM_H
#ifdef _WIN32
#pragma once
#endif

#include "appframework/iappsystem.h"
#include "tier0/utlstringtoken.h"
#include "tier0/utlmap.h"

#include <functional>
#include <memory>

class CAudioSource;
class IAudioCacheHandle;
class IAudioDecoder;
struct SoundSystemUnk1_t;
struct SoundSystemUnk2_t;
struct VoiceContainerParamMem_t;

//-----------------------------------------------------------------------------
// The sound system ("SoundSystem001")
//-----------------------------------------------------------------------------
// AMNOTE: Incomplete, only the methods with a comment are typed. The others hold their place: do not call them. The two smart
// pointers to incomplete classes need the class, with its virtual destructor first, before they can be used
abstract_class ISoundSystem : public IAppSystem
{
public:
	virtual void unk001() = 0;
	virtual void unk002() = 0;
	virtual void unk003() = 0;
	virtual void unk004() = 0;
	virtual void unk005() = 0;
	virtual void unk006() = 0;
	virtual void unk007() = 0;
	virtual void unk008() = 0;
	virtual void unk009() = 0;
	virtual void unk0010() = 0;
	virtual void unk0011() = 0;
	virtual void unk0012() = 0;
	virtual void unk0013() = 0;
	virtual void unk0014() = 0;
	virtual void unk0015() = 0;
	virtual void unk0016() = 0;
	virtual void unk0017() = 0;
	virtual void unk0018() = 0;
	virtual void unk0019() = 0;
	virtual void unk0020() = 0;
	virtual void unk0021() = 0;
	virtual void unk0022() = 0;
	virtual void unk0023() = 0;
	virtual void unk0024() = 0;
	virtual void unk0025() = 0;
	virtual void unk0026() = 0;
	virtual void unk0027() = 0;
	virtual void unk0028() = 0;
	virtual void unk0029() = 0;
	virtual void unk0030() = 0;
	virtual void unk0031() = 0;
	virtual void unk0032() = 0;
	virtual void unk0033() = 0;
	virtual void unk0034() = 0;
	virtual void unk0035() = 0;
	virtual void unk0036() = 0;
	virtual void unk0037() = 0;
	virtual void unk0038() = 0;
	virtual void unk0039() = 0;
	virtual void unk0040() = 0;
	virtual void unk0041() = 0;
	virtual void unk0042() = 0;
	virtual void unk0043() = 0;
	virtual void unk0044() = 0;
	virtual void unk0045() = 0;
	virtual void unk0046() = 0;
	virtual void unk0047() = 0;
	virtual void unk0048() = 0;
	virtual void unk0049() = 0;
	virtual void unk0050() = 0;
	virtual void unk0051() = 0;
	virtual void unk0052() = 0;
	virtual void unk0053() = 0;
	virtual void unk0054() = 0;
	virtual void unk0055() = 0;
	virtual void unk0056() = 0;
	virtual void unk0057() = 0;
	virtual void unk0058() = 0;
	virtual void unk0059() = 0;
	virtual void unk0060() = 0;
	virtual void unk0061() = 0;
	virtual void unk0062() = 0;
	virtual void unk0063() = 0;
	virtual void unk0064() = 0;
	virtual void unk0065() = 0;
	virtual void unk0066() = 0;
	virtual void unk0067() = 0;
	virtual void unk0068() = 0;
	virtual void unk0069() = 0;
	virtual void unk0070() = 0;
	virtual void unk0071() = 0;
	virtual void unk0072() = 0;
	virtual void unk0073() = 0;
	virtual void unk0074() = 0;
	virtual void unk0075() = 0;
	virtual void unk0076() = 0;
	virtual void unk0077() = 0;
	virtual void unk0078() = 0;
	virtual void unk0079() = 0;
	virtual void unk0080() = 0;
	virtual void unk0081() = 0;
	virtual void unk0082() = 0;
	virtual void unk0083() = 0;
	virtual void unk0084() = 0;
	virtual void unk0085() = 0;
	virtual void unk0086() = 0;
	virtual void unk0087() = 0;
	virtual void unk0088() = 0;
	virtual void unk0089() = 0;
	virtual void unk0090() = 0;
	virtual void unk0091() = 0;
	virtual void unk0092() = 0;
	virtual void unk0093() = 0;
	virtual void unk0094() = 0;
	virtual void unk0095() = 0;
	virtual void unk0096() = 0;
	virtual void unk0097() = 0;
	virtual void unk0098() = 0;
	virtual void unk0099() = 0;
	virtual void unk00100() = 0;
	virtual void unk00101() = 0;
	virtual void unk00102() = 0;
	virtual void unk00103() = 0;
	virtual void unk00104() = 0;
	virtual void unk00105() = 0;
	virtual void unk00106() = 0;
	virtual void unk00107() = 0;

	// AMNOTE: The decoder of a sound source, the source makes it itself. The caller owns it
	virtual std::unique_ptr< IAudioDecoder > unk00108( CAudioSource *pSource ) = 0;

	// AMNOTE: Adds a function that is kept until the next method removes it; pCallback has to stay valid. Returns its id,
	// 0x7FFFFFFF while the sound system does not run. The voice containers that render on worker threads register themselves here
	virtual int unk00109( std::function< bool() > *pCallback ) = 0;
	virtual void unk00110( int nCallback ) = 0;

	virtual void unk00111() = 0;
	virtual void unk00112() = 0;
	virtual void unk00113() = 0;
	virtual void unk00114() = 0;

	// AMNOTE: Holds the samples of a sound in the cache while the handle exists. The caller owns it
	virtual std::unique_ptr< IAudioCacheHandle > unk00115( SoundSystemUnk1_t *pSound ) = 0;

	virtual void unk00116() = 0;
	virtual void unk00117() = 0;
	virtual void unk00118() = 0;

	// AMNOTE: An object inside the sound system, its first virtual method returns a std::shared_ptr
	virtual void *unk00119() = 0;

	// AMNOTE: A new, empty table of the parameters of a voice container
	virtual std::shared_ptr< CUtlOrderedMap< CUtlStringToken, VoiceContainerParamMem_t > > unk00120() = 0;

	// AMNOTE: Overloads, or at least declared as such: their order differs between the platforms
	virtual void unk00121( SoundSystemUnk1_t *pSound ) = 0;
	virtual void unk00121( SoundSystemUnk2_t *pUnk ) = 0;

	virtual void unk00122() = 0;
	virtual void unk00123() = 0;
};

#endif // ISOUNDSYSTEM_H
