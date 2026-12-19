#include <array>
#include "rccregisters.hpp"
#include "gpioaregisters.hpp"
#include "gpiocregisters.hpp"
#include "Pin.h"
#include "Led.h"
#include "Button.h"
#include "ModeBlink.h"
#include "ModeTree.h"
#include "ModeChess.h"
#include "ModeManager.h"

std::uint32_t SystemCoreClock = 16000000U;
extern "C" int __low_level_init(void)
{
  RCC::CR::HSION::On::Set();
  while (RCC::CR::HSIRDY::NotReady::IsSet())
  {
  }
  
  RCC::CFGR::SW::Hsi::Set();
  while (!RCC::CFGR::SWS::Hsi::IsSet())
  {
  }
  
  RCC::APB2ENR::SYSCFGEN::Enable::Set();
  return 1;
}

void delay(int cycles)
{
  for (int i = 0; i < cycles; ++i)
  {
    asm volatile ("");
  }
}

Pin<GPIOC::ODR, 5> pin5;
Pin<GPIOC::ODR, 8> pin8;
Pin<GPIOC::ODR, 9> pin9;
Pin<GPIOA::ODR, 5> pin5a;

Pin<GPIOC::IDR, 13> pinButton;
Button button(pinButton);

Led led1(pin5a);
Led led2(pin9);
Led led3(pin8);
constexpr std::uint32_t ledsCount = 3U;
std::array<ILed*, ledsCount> leds = {&led1, &led2, &led3};

ModeBlink<ledsCount> modeBlink(leds);
ModeTree<ledsCount> modeTree(leds);
ModeChess<ledsCount> modeChess(leds);
constexpr std::uint32_t modesCount = 3U;
std::array<IMode*, modesCount> modes = {&modeBlink, &modeTree, &modeChess};

int main(void)
{
  RCC::AHB1ENR::GPIOAEN::Enable::Set();
  RCC::AHB1ENR::GPIOCEN::Enable::Set();
  
  GPIOA::MODER::MODER5::Output::Set();
  GPIOC::MODER::MODER5::Output::Set();
  GPIOC::MODER::MODER8::Output::Set();
  GPIOC::MODER::MODER9::Output::Set();
  std::uint32_t mdie Number = 0;

  float myFloat = 100'000'000;
  myFloat += 1;
  
  
  
  while (1)
  {
    bool currentState = button.IsPushed();

    if (!prevState && currentState)
    {
      modeManager.NextMode();
    }

    prevState = currentState;
    modeManager.UpdateCurrentMode();
    delay(1500000);
  }
}
