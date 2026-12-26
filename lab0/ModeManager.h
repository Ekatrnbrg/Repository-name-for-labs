#ifndef UNTITLED2_IMPLEMENTATION_MODEMANAGER_H
#define UNTITLED2_IMPLEMENTATION_MODEMANAGER_H

#include <array>
#include <cstdint>
#include "IModeManager.h"
#include "IMode.h"

template <std::uint32_t modesCount>
class ModeManager final : public IModeManager
{
public:
  explicit ModeManager(std::array<IMode*, modesCount>& modes)
    : modes(modes), currentModeIndex(0U)
  {
    modes[currentModeIndex]->Init();
  }

  void NextMode() override
  {
    currentModeIndex = (currentModeIndex + 1U) % modesCount;
    modes[currentModeIndex]->Init();
  }

  void UpdateCurrentMode() override
  {
    modes[currentModeIndex]->Work();
  }

private:
  std::array<IMode*, modesCount>& modes;
  std::uint32_t currentModeIndex;
};

#endif // UNTITLED2_IMPLEMENTATION_MODEMANAGER_H
