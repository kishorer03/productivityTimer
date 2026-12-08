#include "main.h"

//global variables
proTimer_trace_t mobj;

void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  ARDUINO_PIN_INIT();
  DISPLAY_INIT();
  PROTIMER_INIT(&mobj);  
}

void loop() {
  // put your main code here, to run repeatedly:
  static uint8_t button1;
  static uint8_t button2;
  static uint8_t button3;
  static uint32_t g_tick = millis();
  static Tick_event_t e;

  button1 = digitalRead(BUTTON_1);
  button2 = digitalRead(BUTTON_2);
  button3 = digitalRead(BUTTON_3);

  uint8_t buttonStatus = (button1<<2) | (button2<<1) | (button3);

  buttonStatus = debounceButtonStatus(buttonStatus);

  if(buttonStatus == 7){
    uint32_t l_tick = millis();
    if((l_tick - g_tick) >= 100){
      e.sig.sig = TICK;
      e.val += 1;
      PROTIMER_EVENT_HANDLER(&mobj,(event_t*)&e);
      g_tick = millis();
    }
  }else{
    if(buttonStatus == 3){
      e.sig.sig = INC_TIME;
    }else if(buttonStatus == 5){
      e.sig.sig = DEC_TIME;
    }else if(buttonStatus == 6){
      e.sig.sig = START_PAUSE;
    }else if(buttonStatus == 1){
      e.sig.sig = ABORT;
    }
    PROTIMER_EVENT_HANDLER(&mobj,(event_t*)&e);
    g_tick = millis();
    e.val = 0;
  }

}

void PROTIMER_EVENT_HANDLER(proTimer_trace_t * const mobj,event_t *const e){

  proTimer_states_t prev_state = mobj->curr_state;
  proTimer_event_status_t event_status = PROTIMER_STATE_HANDLER(mobj , e);

  if(event_status == EVENT_TRANSITION){
      proTimer_states_t curr_state = mobj->curr_state;
      event_t dum_event;

      mobj->curr_state = prev_state;
      dum_event.sig = EXIT;
      PROTIMER_STATE_HANDLER(mobj , &dum_event);

      mobj->curr_state = curr_state;
      dum_event.sig = ENTRY;
      PROTIMER_STATE_HANDLER(mobj , &dum_event);

  }

  e->sig = NONE;

}

void ARDUINO_PIN_INIT(){
  pinMode(BUTTON_1, INPUT_PULLUP);
  pinMode(BUTTON_2, INPUT_PULLUP);
  pinMode(BUTTON_3, INPUT_PULLUP);
  pinMode(BUZZER_PIN, OUTPUT);
}

uint8_t debounceButtonStatus(uint8_t buttonStatus){

  if(buttonStatus != 7){
    uint32_t buttonTime = millis();
    while((millis() - buttonTime)<80);
    buttonStatus = (digitalRead(BUTTON_1)<<2) | (digitalRead(BUTTON_2)<<1) | (digitalRead(BUTTON_3));
  }
  return buttonStatus;
}
