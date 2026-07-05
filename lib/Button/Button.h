#pragma once

#include <Arduino.h>
#include <functional>

class Button {
public:
  using Callback = std::function<void()>;

  enum class Event {
    kPressed,
    kReleased,
    kLongPress,
    kDoubleClick
  };

  Button(uint8_t pin, bool activeLow = true);

  void setup();
  void loop();

  void setDebounceMs(uint16_t debounceMs);
  void setLongPressMs(uint16_t longPressMs);
  void setDoubleClickMs(uint16_t doubleClickMs);
  void setAutoRepeatMs(uint16_t autoRepeatMs);

  void onPressed(Callback callback);
  void onReleased(Callback callback);
  void onLongPress(Callback callback);
  void onDoubleClick(Callback callback);

private:
  void fire(Event event);

  uint8_t pin_;
  bool activeLow_;
  bool lastRawState_{false};
  bool stableState_{false};
  bool pressed_{false};
  bool longPressTriggered_{false};
  bool doubleClickPending_{false};
  bool repeatEnabled_{false};
  uint16_t debounceMs_{20};
  uint16_t longPressMs_{800};
  uint16_t doubleClickMs_{250};
  uint16_t autoRepeatMs_{300};
  unsigned long lastChangeMs_{0};
  unsigned long pressStartedMs_{0};
  unsigned long lastClickMs_{0};
  unsigned long lastAutoRepeatMs_{0};

  Callback onPressedCallback_;
  Callback onReleasedCallback_;
  Callback onLongPressCallback_;
  Callback onDoubleClickCallback_;
};
