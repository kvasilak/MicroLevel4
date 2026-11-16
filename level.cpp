/* MicroLevel Four Ride Height controller (c) 2025 Keith Vasilakes / Corvette Engineering */

#include <inttypes.h>
#include <Arduino.h>

#include "level.h"

#define DEBOUNCETIME 20     //miliseconds
#define LONGPRESSTIME 3000
#define BtnRepeatTime 100

CLevel::CLevel():
LevelState(LevelStateManual)
{}

void CLevel::Setup(CCorner *lf, CCorner *rf, CCorner *lr, CCorner *rr)
{
//  Button = btn;
  LF = lf;
  RF = rf;
  LR = lr;
  RR = rr;

//  attachInterrupt(digitalPinToInterrupt(btn),   LevelButton, FALLING );
}

void CLevel::SetState(LevelStates_e state)
{
  LevelState = state;
}

//debounce and check for short press or long press
CLevel::BtnPressType_e CLevel::PressType(uint32_t start, uint32_t end)
{
  CLevel::BtnPressType_e type = CLevel::BtnPressBounce;

  uint32_t time = end - start;

  if(time < DEBOUNCETIME) //debounceing
  {
      type = CLevel::BtnPressBounce;
  }
  else if( time < LONGPRESSTIME) //short press
  {
      type = CLevel::BtnPressShort;
  }
  else //long press
  {
    type = CLevel::BtnPressLong;
  }

  return type;
}

//start timer on press
//Check on release
//If <20ms ignore
//else if < 3 seconds short press event
//if > 3 seconds, long press
void CLevel::BtnHndlerLF(CLevel::LevelEvents_e evt)
{
  static uint32_t StartPress;

Serial.println("BtnHndlerLF");
  switch(evt)
  {
    case EvtButtonPressed: 
    {
      //
      if( (millis() - StartPress) > BtnRepeatTime)
      {
        Serial.println("EvtButtonPressed");
        StartPress = millis();
      }
    }
    break;

    case EvtButtonReleased:
    {
      Serial.println("EvtButtonReleased");
      LF->Event(PressType(StartPress, millis()) );
    }
    break;

    case CLevel::EvtNoEvent:  break;
  }
}

void CLevel::BtnHndlerRF(CLevel::LevelEvents_e evt)
{
  Serial.println("BtnHndlerRF");
  switch(evt)
  {
    case CLevel::EvtButtonPressed: 
    {
      
    }
    break;

    case CLevel::EvtButtonReleased:
    {

    }
    break;

    case CLevel::EvtNoEvent:  break;
  }
}

void CLevel::BtnHndlerLR(CLevel::LevelEvents_e evt)
{
  Serial.println("BtnHndlerLR");
  switch(evt)
  {
    case CLevel::EvtButtonPressed: 
    {
      
    }
    break;

    case CLevel::EvtButtonReleased:
    {

    }
    break;

    case CLevel::EvtNoEvent:  break;
  }
}

void CLevel::BtnHndlerRR(CLevel::LevelEvents_e evt)
{
  Serial.println("BtnHndlerRR");
  switch(evt)
  {
    case CLevel::EvtButtonPressed: 
    {
      
    }
    break;

    case CLevel::EvtButtonReleased:
    {

    }
    break;

    case CLevel::EvtNoEvent:  break;
  }
}

void CLevel::Event( CLevel::Buttons_e btn, CLevel::LevelEvents_e evt) 
{
  //save event
  ThisEvent = evt;
  ThisBtn = btn;
}

void CLevel::Run(void)
{
  if(ThisEvent != EvtNoEvent)
  {
    switch(LevelState)
    {
      case CLevel::LevelStateManual:
      {
        Serial.println("LevelStateManual");
        switch(ThisBtn)
        {
          case CLevel::BtnLF:
          {
            BtnHndlerLF(ThisEvent);
          }
          break;

          case CLevel::BtnRF:
          {
            BtnHndlerRF(ThisEvent);
          }
          break;

          case CLevel::BtnLR:
          {
            BtnHndlerLR(ThisEvent);
          }
          break;

          case CLevel::BtnRR:
          {
            BtnHndlerRR(ThisEvent);
          }
          break;

          case CLevel::BtnAuto:
          {
            BtnHndlerRR(ThisEvent);
          }
          break;
        } 
      }
      break;

      case CLevel::LevelStateAuto:
      {
        Serial.println("LevelStateAuto");

        if(ThisBtn == CLevel::BtnAuto) 
        {
          SetState(CLevel::LevelStateManual);
        }
      }
      break;
    }

    ThisEvent = EvtNoEvent;
  }
}