#pragma once

#include <string>
#include "SFML/Audio.hpp"

class MusicTrack {
public:
	MusicTrack(const std::string& file, bool looping = true);

	void Play();
	void Play(float offsetSeconds);
	void PlayFromBeginning();
	void Stop();
	void Pause();
	void UnPause();

	bool IsPlaying() { return m_track.getStatus() == sf::Music::Status::Playing; }
	bool IsPaused() { return m_track.getStatus() == sf::Music::Status::Paused; }
	bool IsStopped() { return m_track.getStatus() == sf::Music::Status::Stopped; }

	float GetDurationSeconds() { return m_track.getDuration().asSeconds(); }

	void SetLoopPoints(float startSeconds, float endSeconds) { 
		m_track.setLoopPoints({ sf::seconds(startSeconds), sf::seconds(endSeconds - startSeconds) }); 
	}
	float GetLoopStartSeconds() { return m_track.getLoopPoints().offset.asSeconds(); }
	float GetLoopEndSeconds() { return m_track.getLoopPoints().offset.asSeconds() + m_track.getLoopPoints().length.asSeconds(); }

	void SetLooping(bool loop) { m_track.setLooping(loop); }
	bool GetLooping() const { return m_track.isLooping(); }

	void SetVolume(float volume) { m_track.setVolume(volume); }
	float GetVolume() const { return m_track.getVolume(); }

	void SetPan(float pan) { m_track.setPan(pan); }
	float GetPan() const { return m_track.getPan(); }

private:
	sf::Music m_track;
};
