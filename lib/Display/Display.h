#pragma once

#include <Arduino.h>
#include <memory>

#include "IDisplay.h"

class Display {
public:
  static Display& instance() {
    static Display instance;
    return instance;
  }

  Display(const Display&) = delete;
  Display& operator=(const Display&) = delete;

  void setup();
  void loop();

  void setDisplay(std::unique_ptr<IDisplay> display);
  IDisplay& currentDisplay();

private:
  Display() = default;
  std::unique_ptr<IDisplay> display_;
};
