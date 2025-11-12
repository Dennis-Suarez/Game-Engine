#pragma once
#include <vector>
#include <string>
#include "SFML/Audio.hpp"
enum class SFXPlayOrder
{
	Random = 0,
	In_Order =1,
	Reversed = 2
};

class SFX
{
public:
	SFX(const std::vector<std::string>& sounds);
	
	void Play();
	void Stop();
	void Pause();
	void UnPause();

	void SetVolume(float volume) { m_minVolume = volume; m_maxVolume = volume; }
	void SetMaxVolume(float volume) { m_maxVolume = volume;}
	void SetMinVolume(float volume) { m_minVolume = volume;}
	void SetVolumeRange(float min,float max) { m_minVolume = min; m_maxVolume = max; }

	float GetVolume() const { return(m_minVolume + m_maxVolume) / 2.0f; }
	float GetMinVolume() const { return m_minVolume; }
	float GetMaxVolume() const { return m_maxVolume; }
	
	void SetPitch(float pitch) { m_minPitch = pitch; m_maxPitch = pitch; SyncPitchAndSemitones(false);}
	void SetMaxPitch(float pitch) { m_maxPitch = pitch; SyncPitchAndSemitones(false);}
	void SetMinPitch(float pitch) { m_minPitch = pitch; SyncPitchAndSemitones(false);}
	void SetPitchRange(float min, float max) { m_minPitch = min; m_maxPitch = max; SyncPitchAndSemitones(false);}

	float GetPitch() const { return(m_minPitch + m_maxPitch) / 2.0f; }
	float GetMinPitch() const { return m_minPitch; }
	float GetMaxPitch() const { return m_maxPitch; }

	void SetSemitones(int semitone) { m_minSemitones = semitone; m_maxSemitones = semitone; SyncPitchAndSemitones(true); }
	void SetMaxSemitones(int semitone) { m_maxSemitones = semitone; SyncPitchAndSemitones(true); }
	void SetMinSemitones(int semitone) { m_minSemitones = semitone; SyncPitchAndSemitones(true); }
	void SetSemitonesRange(int min, int max) { m_minSemitones = min; m_maxSemitones = max; SyncPitchAndSemitones(true); }

	int GetSemitones() const { return(m_minSemitones + m_maxSemitones) / 2; }
	int GetMinSemitones() const { return m_minSemitones; }
	int GetMaxSemitones() const { return m_maxSemitones; }

	void SetPan(float pan) { m_pan = pan; }
	float GetPan() const { return m_pan; }

	void SetClipPlayOrder(SFXPlayOrder order) { m_clipPlayOrder = order; }
	SFXPlayOrder GetClipPlayOrder() const { return m_clipPlayOrder; }

private:
	void SyncPitchAndSemitones(bool useSemitones);
private:
	std::vector<sf::Sound> m_sounds;

	float m_minVolume = 50.0f;
	float m_maxVolume = 50.0f;

	float m_minPitch = 1.0f;
	float m_maxPitch = 1.0f;
	int m_minSemitones = 0;
	int m_maxSemitones = 0;

	SFXPlayOrder m_clipPlayOrder = SFXPlayOrder::Random;

	int m_playIndex = 0;

	float m_pan = 0.0f;
};

