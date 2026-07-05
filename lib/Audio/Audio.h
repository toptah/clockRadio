#pragma once

#include <Arduino.h>
#include <functional>

class Audio {
public:
  enum class PlaybackState {
    kStopped,
    kPlaying,
    kMuted,
    kAlarm,
    kRadioPreparing,
    kRadioPlaying
  };

  using AudioCallbacks = std::function<void()>;

  static Audio& instance() {
    static Audio instance;
    return instance;
  }

  Audio(const Audio&) = delete;
  Audio& operator=(const Audio&) = delete;

  void setup();
  void loop();

  void setVolume(uint8_t volume);
  uint8_t volume() const;

  void play();
  void stop();
  void mute();
  void unmute();
  bool isMuted() const;

  void playAlarmTone();
  void stopAlarmTone();

  void prepareInternetRadio(const String& url);
  void startInternetRadio();
  void stopInternetRadio();

  PlaybackState playbackState() const;

  void setPlaybackStateChangedCallback(AudioCallbacks callback);

private:
  Audio() = default;

  void updatePlaybackState(PlaybackState state);

  bool initialized_{false};
  bool muted_{false};
  uint8_t volume_{18};
  PlaybackState playbackState_{PlaybackState::kStopped};
  String radioUrl_{};
  AudioCallbacks playbackStateChangedCallback_;
};
