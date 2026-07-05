#include "Display.h"

#include "LCD2004Display.h"

void Display::setup() {
  if (!display_) {
    display_ = std::make_unique<LCD2004Display>();
  }
  display_->setup();
}

void Display::loop() {
  if (display_) {
    display_->loop();
  }
}

void Display::setDisplay(std::unique_ptr<IDisplay> display) {
  display_ = std::move(display);
  if (display_) {
    display_->setup();
  }
}

IDisplay& Display::currentDisplay() {
  if (!display_) {
    display_ = std::make_unique<LCD2004Display>();
    display_->setup();
  }
  return *display_;
}
