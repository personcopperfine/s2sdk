#ifndef ISOUNDOPSYSTEM_H
#define ISOUNDOPSYSTEM_H

#ifdef _WIN32
#pragma once
#endif

#include <appframework/iappsystem.h>
#include <tier0/basetypes.h>
#include <tier0/utlstringtoken.h>
#include <tier0/utlsymbol.h>
#include <tier0/utlvector.h>

#include <soundsystem/isoundeventmanager.h>

class CSosOperatorStack;

// Identifies a running soundevent or soundevent stack.
class SoundEventGuid_t
{
public:
	SoundEventGuid_t( uint32 nGuid = 0 ) : m_unk001( nGuid ) {}

	uint32 GetValue() const { return m_unk001; }

private:
	uint32 m_unk001;
};

// void * parameters and return values point to structures that are not declared here.
abstract_class ISoundOpSystem : public IAppSystem, public ISoundEventManager
{
public:
	virtual SoundEventGuid_t StartSoundEvent( const char *pName, int nSourceEntityIndex, bool bUnk ) = 0;
	virtual SoundEventGuid_t StartSoundEvent( const char *pName, void *pInfo ) = 0;
	virtual SoundEventGuid_t StartSoundEvent( void *pInfo ) = 0;
	virtual SoundEventGuid_t StartStack( const char *pName, int nSourceEntityIndex, bool bUnk ) = 0;

	virtual void unk1101( SoundEventGuid_t guid ) = 0;
	virtual bool unk1102( SoundEventGuid_t guid ) = 0;
	virtual bool unk1102( uint32 nSoundEventHash, int nSourceEntityIndex ) = 0;
	virtual bool unk1102( const char *pName, int nSourceEntityIndex ) = 0;
	virtual bool unk1103( SoundEventGuid_t guid ) = 0;
	virtual void unk1104( int8 nUnk ) = 0;
	virtual void unk1105( bool bUnk ) = 0;
	virtual bool PauseSoundEvent( SoundEventGuid_t guid ) = 0;
	virtual bool PauseSoundEvents( uint32 nSoundEventHash, int nSourceEntityIndex ) = 0;
	virtual bool PauseSoundEvents( const char *pName, int nSourceEntityIndex ) = 0;
	virtual void unk2101( uint8 nUnk, uint8 nUnk2 ) = 0;
	virtual bool UnpauseSoundEvent( SoundEventGuid_t guid ) = 0;
	virtual bool UnpauseSoundEvents( uint32 nSoundEventHash, int nSourceEntityIndex ) = 0;
	virtual bool UnpauseSoundEvents( const char *pName, int nSourceEntityIndex ) = 0;
	virtual void UnpauseAllSoundEvents() = 0;
	virtual CSosOperatorStack *GetStack( uint32 nStackHash ) = 0;
	virtual void *unk3101( uint32 nStackHash ) = 0;
	virtual bool SetSoundEventField( SoundEventGuid_t guid, CUtlStringToken nFieldToken, const CSosFieldData &data, int16 nUnk ) = 0;
	virtual bool SetSoundEventFields( SoundEventGuid_t guid, const void *pFields, int nCount ) = 0;
	virtual bool SetSoundEventFieldByName( SoundEventGuid_t guid, const char *pFieldName, const CSosFieldData &data, int16 nUnk ) = 0;
	virtual bool SetLibraryStackField( uint32 nStackHash, CUtlStringToken nFieldToken, const CSosFieldData &data, int16 nElement ) = 0;
	virtual bool SetLibraryStackFields( uint32 nStackHash, const void *pFields, int nCount ) = 0;
	virtual bool SetLibraryStackField( const char *pStackName, const char *pPrefix, const char *pFieldName, const CSosFieldData &data, int16 nElement ) = 0;
	virtual bool SetLibraryStackFieldByName( const char *pStackName, const char *pFieldName, const CSosFieldData &data, int16 nElement ) = 0;
	virtual bool GetStackField( const uint32 *pStackAndField, CSosFieldData *pData, int16 nElement ) = 0;
	virtual bool GetStackField( uint32 nStackHash, CUtlStringToken nFieldToken, CSosFieldData *pData, int16 nElement ) = 0;
	virtual bool GetStackField( const char *pStackName, const char *pPrefix, const char *pFieldName, CSosFieldData *pData, int16 nElement ) = 0;
	virtual bool GetStackFieldByName( const char *pStackName, const char *pFieldName, CSosFieldData *pData, int16 nElement ) = 0;
	virtual uint8 GetStackFieldType( const char *pStackName, const char *pPrefix, const char *pFieldName ) = 0;
	virtual CUtlStringToken GetFieldToken( const char *pPrefix, const char *pFieldName ) = 0;
	virtual CUtlStringToken GetFieldTokenByName( const char *pFieldName ) = 0;
	virtual uint32 GetStackHash( const char *pStackName ) = 0;
	virtual int unk4101( SoundEventGuid_t guid ) = 0;
	virtual bool unk4102( SoundEventGuid_t guid ) = 0;
	virtual bool unk4103( SoundEventGuid_t guid ) = 0;
	virtual float GetSoundEventElapsedTime( SoundEventGuid_t guid ) = 0;
	virtual float GetSoundEventVoiceElapsedTime( SoundEventGuid_t guid ) = 0;
	virtual float GetSoundEventVoiceSeekTime( SoundEventGuid_t guid ) = 0;
	virtual void unk5101( const char *pName, CUtlVector<const char *> *pOut ) = 0;
	virtual bool CanSetStackField( uint32 nStackHash, CUtlStringToken nFieldToken, const CSosFieldData &data, int *pElementCount ) = 0;
	virtual bool CanSetStackField( uint32 nStackHash, const char *pPrefix, const char *pFieldName, const CSosFieldData &data, int *pElementCount ) = 0;
	virtual uint32 unk6101( uint8 nType ) = 0;
	virtual int GetFieldTypeSize( uint8 nType ) = 0;
	virtual int GetFieldTypeElementCount( uint8 nType ) = 0;
	virtual CSosFieldData *CreateFieldDataFromKV3( KeyValues3 *pKeyValues3 ) = 0;
	virtual CSosFieldData *CreateFieldDataFromString( uint32 nSoundEventHash, const char *pFieldName, const char *pValue ) = 0;
	virtual CSosFieldData *CreateFieldDataFromString( const char *pName, const char *pFieldName, const char *pValue ) = 0;
	virtual CSosFieldData *CreateFieldData( uint8 nType, const void *pData ) = 0;
	virtual UtlSymId_t AddSymbol( const char *pString ) = 0;
	virtual UtlSymId_t FindSymbol( const char *pString ) = 0;
	virtual const char *GetSymbolString( UtlSymId_t nSymbol ) = 0;
	virtual bool IsValidStack( uint32 nStackHash ) = 0;
	virtual uint16 GetNextSeed() = 0;
	virtual const char *unk7101( SoundEventGuid_t guid ) = 0;
	virtual int unk7102( void *pUnk, uint8 *pUnk2, int nUnk, int nUnk2, void *pUnk3 ) = 0;
	virtual const char *unk7103( int8 nIndex ) = 0;
	virtual void GetSoundEventGuids( CUtlVector<SoundEventGuid_t> *pOut ) = 0;
	virtual bool IsToolsDetailedDebugging() = 0;
	virtual void SetToolsDetailedDebugging( bool bEnabled ) = 0;
	virtual void *unk8101( uint32 nUnk ) = 0;
	virtual void unk8102( SoundEventGuid_t guid ) = 0;
	virtual uint32 unk8103( const char *pString ) = 0;
	virtual bool unk8104( KeyValues *pKeyValues, KeyValues3 *pKeyValues3 ) = 0;
	virtual bool unk8105( KeyValues3 *pKeyValues3, KeyValues *pKeyValues ) = 0;
	virtual void unk8106( uint32 nStackHash, KeyValues3 *pKeyValues3 ) = 0;
	virtual void unk8107( uint32 nStackHash, KeyValues3 *pKeyValues3 ) = 0;
	virtual void unk8108( void *pUnk ) = 0;
	virtual void unk8109( void *pUnk ) = 0;
	virtual const char *unk8110( SoundEventGuid_t guid, CUtlStringToken nFieldToken ) = 0;
	virtual const char *unk8110( uint32 nStackHash, CUtlStringToken nFieldToken ) = 0;
	virtual const char *GetStackName( uint32 nStackHash ) = 0;
	virtual CEntityIndex GetSoundEventSourceEntityIndex( SoundEventGuid_t guid ) = 0;
	virtual bool GetSoundEventField( SoundEventGuid_t guid, CUtlStringToken nFieldToken, CSosFieldData *pData, int16 nElement ) = 0;
	virtual bool GetSoundEventFieldByName( SoundEventGuid_t guid, const char *pFieldName, CSosFieldData *pData, int16 nElement ) = 0;
	virtual uint16 GetSoundEventSeed( SoundEventGuid_t guid ) = 0;
	virtual int8 unk9101( SoundEventGuid_t guid ) = 0;
	virtual CUtlStringToken unk9102( SoundEventGuid_t guid ) = 0;
	virtual CUtlStringToken unk9103( SoundEventGuid_t guid ) = 0;
	virtual CUtlStringToken unk9104( SoundEventGuid_t guid ) = 0;
	virtual uint32 unk9105( uint32 **ppUnk ) = 0;
	virtual const char *unk9106( void *pUnk, int nIndex ) = 0;
	virtual void unk9107( const char *pName, CUtlVector<const char *> *pOut, uint8 nType ) = 0;
	virtual void unk9108( int nUnk ) = 0;
	virtual void Lock() = 0;
	virtual void Unlock() = 0;
	virtual void ParseStackKV3ForErrors( KeyValues3 *pKeyValues3, void *pUnk ) = 0;
};

#endif // ISOUNDOPSYSTEM_H
