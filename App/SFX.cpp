#include "SFX.h"
#include "app.h"
#include "..\\Utils\MathUtils.h"

SFX::SFX(const std::vector<std::string>& sounds)
{
	App& app = App::GetApp();
	for (const std::string& sound : sounds) {
		m_sounds.emplace_back(app.GetSoundBuffer(sound));
	}
}

void SFX::Play()
{
	assert(m_sounds.size() > 0 && "Playing sound effect with no sounds");
	Stop();
	const int soundCount = static_cast<int>(m_sounds.size());

	switch (m_clipPlayOrder)
	{
	case SFXPlayOrder::Random:
		m_playIndex = Math::RandRange(0, soundCount);
		break;
	case SFXPlayOrder::In_Order:
		m_playIndex = (m_playIndex + 1) % soundCount;
		break;
	case SFXPlayOrder::Reversed:
		m_playIndex = (m_playIndex + soundCount - 1) % soundCount;
		break;
	}

	m_sounds[m_playIndex].setVolume(Math::RandRange(m_minVolume, m_maxVolume));
	m_sounds[m_playIndex].setPitch(Math::RandRange(m_minPitch, m_maxPitch));
	m_sounds[m_playIndex].setPan(m_pan);

	m_sounds[m_playIndex].play();
}

void SFX::Stop()
{
	if (m_sounds.size() <= m_playIndex) {
		return;
	}
	m_sounds[m_playIndex].stop();
}

void SFX::Pause()
{
	if (m_sounds.size() <= m_playIndex) {
		return;
	}
	if (m_sounds[m_playIndex].getStatus() == sf::Sound::Status::Playing) {
		m_sounds[m_playIndex].pause();
	}
}

void SFX::UnPause()
{
	if (m_sounds.size() <= m_playIndex) {
		return;
	}
	if (m_sounds[m_playIndex].getStatus() == sf::Sound::Status::Paused) {
		m_sounds[m_playIndex].play();
	}
}

void SFX::SyncPitchAndSemitones(bool useSemitones)
{
	if (useSemitones)
	{
		m_minPitch = powf(1.05946f, static_cast<float>(m_minSemitones));
		m_maxPitch = powf(1.05946f, static_cast<float>(m_maxSemitones));
	}
	else
	{
		m_minSemitones = static_cast<int>(lroundf(log10f(m_minPitch) / log10f(1.05946f)));
		m_maxSemitones = static_cast<int>(lroundf(log10f(m_maxPitch) / log10f(1.05946f)));
	}
}
