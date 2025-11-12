#include "MusicTrack.h"

MusicTrack::MusicTrack(const std::string& file, bool looping)
	: m_track(file)
{
	SetVolume(50.0f);
	SetLooping(looping);
}

void MusicTrack::Play()
{
	m_track.play();
}

void MusicTrack::Play(float offsetSeconds)
{
	m_track.setPlayingOffset(sf::seconds(offsetSeconds));
	Play();
}

void MusicTrack::PlayFromBeginning()
{
	Stop();
	Play();
}

void MusicTrack::Stop()
{
	m_track.stop();
}

void MusicTrack::Pause()
{
	m_track.pause();
}

void MusicTrack::UnPause()
{
	Play();
}
