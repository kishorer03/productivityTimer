#include "main.h"

//global variables
proTimer_trace_t mobj;

void STATE_TABLE_INIT(){
  static fun_ptr_t state_table[5][7]{
    [IDLE] = {PROTIMER_IDLE_HANDLER_ENTRY,PROTIMER_IDLE_HANDLER_EXIT,PROTIMER_IDLE_HANDLER_INC_TIME,NULL,PROTIMER_IDLE_HANDLER_START_PAUSE,NULL,PROTIMER_IDLE_HANDLER_TICK},
    [SET_TIMER] = {PROTIMER_SETTIMER_HANDLER_ENTRY,PROTIMER_SETTIMER_HANDLER_EXIT,PROTIMER_SETTIMER_HANDLER_INC_TIME,PROTIMER_SETTIMER_HANDLER_DEC_TIME,PROTIMER_SETTIMER_HANDLER_START_PAUSE,PROTIMER_SETTIMER_HANDLER_ABORT,NULL},
    [STAT] = {PROTIMER_STAT_HANDLER_ENTRY,PROTIMER_STAT_HANDLER_EXIT,NULL,NULL,NULL,NULL,PROTIMER_STAT_HANDLER_TICK},
    [COUNTDOWN] = {PROTIMER_COUNTDOWN_HANDLER_ENTRY,PROTIMER_COUNTDOWN_HANDLER_EXIT,NULL,NULL,PROTIMER_COUNTDOWN_HANDLER_START_PAUSE,PROTIMER_COUNTDOWN_HANDLER_ABORT,PROTIMER_COUNTDOWN_HANDLER_TICK},
    [PAUSE] = {PROTIMER_PAUSE_HANDLER_ENTRY,PROTIMER_PAUSE_HANDLER_EXIT,PROTIMER_PAUSE_HANDLER_INC_TIME,PROTIMER_PAUSE_HANDLER_DEC_TIME,PROTIMER_PAUSE_HANDLER_START_PAUSE,PROTIMER_PAUSE_HANDLER_ABORT,NULL}
  };
  mobj.state_table = (uint32_t*)state_table;
}

void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  ARDUINO_PIN_INIT();
  DISPLAY_INIT();
  STATE_TABLE_INIT();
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
  
  proTimer_event_status_t event_status = ((fun_ptr_t)(mobj->state_table[MAX_EVENTS*(mobj->curr_state) + e->sig]))(mobj,e);

  if(event_status == EVENT_TRANSITION){
      proTimer_states_t curr_state = mobj->curr_state;
      event_t dum_event;

      mobj->curr_state = prev_state;
      dum_event.sig = EXIT;
      ((fun_ptr_t)(mobj->state_table[MAX_EVENTS*(mobj->curr_state) + dum_event.sig]))(mobj,e);

      mobj->curr_state = curr_state;
      dum_event.sig = ENTRY;
      ((fun_ptr_t)(mobj->state_table[MAX_EVENTS*(mobj->curr_state) + dum_event.sig]))(mobj,e);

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
