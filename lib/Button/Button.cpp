#include "Button.h"

Button::Button(uint8_t pin, bool activeLow)
    : pin_(pin), activeLow_(activeLow) {}

void Button::setup() {
  pinMode(pin_, INPUT_PULLUP);
  lastRawState_ = readRawState();
  stableState_ = lastRawState_;
  pressed_ = false;
  longPressTriggered_ = false;
  doubleClickPending_ = false;
  repeatEnabled_ = false;
  lastChangeMs_ = millis();
}

void Button::loop() {
  const bool raw = readRawState();
  const unsigned long now = millis();

  if (raw != lastRawState_) {
    lastRawState_ = raw;
    lastChangeMs_ = now;
    return;
  }

  if (now - lastChangeMs_ < debounceMs_) {
    return;
  }

  const bool state = raw;
  if (state != stableState_) {
    stableState_ = state;
    if (stableState_) {
      fire(Event::kPressed);
      pressed_ = true;
      longPressTriggered_ = false;
      repeatEnabled_ = false;
      pressStartedMs_ = now;
      lastAutoRepeatMs_ = now;
      if (doubleClickPending_ && now - lastClickMs_ < doubleClickMs_) {
        fire(Event::kDoubleClick);
        doubleClickPending_ = false;
      } else {
        doubleClickPending_ = true;
      }
      lastClickMs_ = now;
    } else {
      fire(Event::kReleased);
      pressed_ = false;
      longPressTriggered_ = false;
      repeatEnabled_ = false;
    }
  }

  if (pressed_ && !longPressTriggered_ && now - pressStartedMs_ >= longPressMs_) {
    longPressTriggered_ = true;
    repeatEnabled_ = true;
    fire(Event::kLongPress);
  }

  if (pressed_ && repeatEnabled_ && now - lastAutoRepeatMs_ >= autoRepeatMs_) {
    lastAutoRepeatMs_ = now;
    fire(Event::kLongPress);
  }
}

void Button::setDebounceMs(uint16_t debounceMs) {
  debounceMs_ = debounceMs;
}

void Button::setLongPressMs(uint16_t longPressMs) {
  longPressMs_ = longPressMs;
}

void Button::setDoubleClickMs(uint16_t doubleClickMs) {
  doubleClickMs_ = doubleClickMs;
}

void Button::setAutoRepeatMs(uint16_t autoRepeatMs) {
  autoRepeatMs_ = autoRepeatMs;
}

void Button::onPressed(Callback callback) {
  onPressedCallback_ = std::move(callback);
}

void Button::onReleased(Callback callback) {
  onReleasedCallback_ = std::move(callback);
}

void Button::onLongPress(Callback callback) {
  onLongPressCallback_ = std::move(callback);
}

void Button::onDoubleClick(Callback callback) {
  onDoubleClickCallback_ = std::move(callback);
}

void Button::fire(Event event) {
  switch (event) {
    case Event::kPressed:
      if (onPressedCallback_) {
        onPressedCallback_();
      }
      break;
    case Event::kReleased:
      if (onReleasedCallback_) {
        onReleasedCallback_();
      }
      break;
    case Event::kLongPress:
      if (onLongPressCallback_) {
        onLongPressCallback_();
      }
      break;
    case Event::kDoubleClick:
      if (onDoubleClickCallback_) {
        onDoubleClickCallback_();
      }
      break;
  }
}

bool Button::readRawState() const {
  return activeLow_ ? (digitalRead(pin_) == LOW) : (digitalRead(pin_) == HIGH);
}
