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
void CLevel::BtnHndlerLRU(CLevel::LevelEvents_e evt)
{
  static uint32_t StartPress;

  Serial.println("BtnHndlerLRU");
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

void CLevel::BtnHndlerLRD(CLevel::LevelEvents_e evt)
{
  Serial.println("BtnHndlerLRD");
  switch(evt)
  {
    case CLevel::EvtButtonPressed: 
    {
      Serial.println("EvtButtonPressed");
    }
    break;

    case CLevel::EvtButtonReleased:
    {
      Serial.println("EvtButtonReleased");
    }
    break;

    case CLevel::EvtNoEvent:  break;
  }
}

void CLevel::BtnHndlerRRU(CLevel::LevelEvents_e evt)
{
  Serial.println("BtnHndlerRRU");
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

void CLevel::BtnHndlerRRD(CLevel::LevelEvents_e evt)
{
  Serial.println("BtnHndlerRRD");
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
          case CLevel::BtnLRU:
          {
            BtnHndlerLRU(ThisEvent);
          }
          break;

          case CLevel::BtnLRD:
          {
            BtnHndlerLRD(ThisEvent);
          }
          break;

          case CLevel::BtnRRU:
          {
            BtnHndlerRRU(ThisEvent);
          }
          break;

          case CLevel::BtnRRD:
          {
            BtnHndlerRRD(ThisEvent);
          }
          break;

          // case CLevel::BtnAuto:
          // {
          //   BtnHndlerRR(ThisEvent);
          // }
          // break;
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