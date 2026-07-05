#include "Audio.h"

namespace {
constexpr uint8_t kMaxVolume = 21;
}

void Audio::setup() {
  initialized_ = true;
  volume_ = 18;
  muted_ = false;
  playbackState_ = PlaybackState::kStopped;
  Serial.println("Audio module ready");
}

void Audio::loop() {
  if (!initialized_) {
    setup();
  }
}

void Audio::setVolume(uint8_t volume) {
  volume_ = (volume > kMaxVolume) ? kMaxVolume : volume;
  if (volume_ == 0) {
    muted_ = true;
  }
}

uint8_t Audio::volume() const {
  return volume_;
}

void Audio::play() {
  if (playbackState_ == PlaybackState::kMuted) {
    updatePlaybackState(PlaybackState::kMuted);
    return;
  }
  updatePlaybackState(PlaybackState::kPlaying);
}

void Audio::stop() {
  updatePlaybackState(PlaybackState::kStopped);
}

void Audio::mute() {
  muted_ = true;
  updatePlaybackState(PlaybackState::kMuted);
}

void Audio::unmute() {
  muted_ = false;
  if (playbackState_ == PlaybackState::kMuted) {
    updatePlaybackState(PlaybackState::kStopped);
  }
}

bool Audio::isMuted() const {
  return muted_;
}

void Audio::playAlarmTone() {
  updatePlaybackState(PlaybackState::kAlarm);
}

void Audio::stopAlarmTone() {
  if (playbackState_ == PlaybackState::kAlarm) {
    updatePlaybackState(PlaybackState::kStopped);
  }
}

void Audio::prepareInternetRadio(const String& url) {
  radioUrl_ = url;
  updatePlaybackState(PlaybackState::kRadioPreparing);
}

void Audio::startInternetRadio() {
  if (radioUrl_.isEmpty()) {
    return;
  }
  updatePlaybackState(PlaybackState::kRadioPlaying);
}

void Audio::stopInternetRadio() {
  if (playbackState_ == PlaybackState::kRadioPlaying || playbackState_ == PlaybackState::kRadioPreparing) {
    updatePlaybackState(PlaybackState::kStopped);
  }
}

Audio::PlaybackState Audio::playbackState() const {
  return playbackState_;
}

void Audio::setPlaybackStateChangedCallback(AudioCallbacks callback) {
  playbackStateChangedCallback_ = std::move(callback);
}

void Audio::updatePlaybackState(PlaybackState state) {
  if (playbackState_ == state) {
    return;
  }
  playbackState_ = state;
  if (playbackStateChangedCallback_) {
    playbackStateChangedCallback_();
  }
}
