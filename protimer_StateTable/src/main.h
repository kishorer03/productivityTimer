#ifndef MAIN_H
#define MAIN_H

#include <Arduino.h>
#include "lcd.h"

//BUTTONS
#define BUTTON_1    2
#define BUTTON_2    3
#define BUTTON_3    6

//BUZZER PINS
#define BUZZER_PIN  5


typedef enum{
    IDLE,
    SET_TIMER,
    STAT,
    COUNTDOWN,
    PAUSE,
    MAX_STATES
}proTimer_states_t;

typedef enum{
    ENTRY,
    EXIT,
    INC_TIME,
    DEC_TIME,
    START_PAUSE,
    ABORT,
    TICK,
    MAX_EVENTS,
    NONE
}proTimer_event_t;

typedef enum{
    EVENT_IGNORED,
    EVENT_FINISHED,
    EVENT_TRANSITION
}proTimer_event_status_t;




typedef struct{
    proTimer_event_t sig;
}event_t;


typedef struct{
    event_t sig;
    uint8_t val;
}Tick_event_t;

typedef struct proTimer_trace proTimer_trace_t;

typedef proTimer_event_status_t(*fun_ptr_t)(proTimer_trace_t * const mobj,event_t const *const e);

struct proTimer_trace{
    uint32_t curr_time;
    uint32_t elap_time;
    uint32_t pro_time;
    proTimer_states_t curr_state;
    uint32_t* state_table;
};

//FUNCTION DEFINITION
void ARDUINO_PIN_INIT();
uint8_t debounceButtonStatus(uint8_t buttonStatus);

void PROTIMER_EVENT_HANDLER(proTimer_trace_t * const mobj,event_t *const e);
void PROTIMER_INIT(proTimer_trace_t *const mobj);
proTimer_event_status_t PROTIMER_STATE_HANDLER(proTimer_trace_t * const mobj,event_t const *const e);

proTimer_event_status_t PROTIMER_IDLE_HANDLER(proTimer_trace_t * const mobj,event_t const *const e);
proTimer_event_status_t PROTIMER_SETTIMER_HANDLER(proTimer_trace_t * const mobj,event_t const *const e);
proTimer_event_status_t PROTIMER_COUNTDOWN_HANDLER(proTimer_trace_t * const mobj,event_t const *const e);
proTimer_event_status_t PROTIMER_PAUSE_HANDLER(proTimer_trace_t * const mobj,event_t const *const e);
proTimer_event_status_t PROTIMER_STAT_HANDLER(proTimer_trace_t * const mobj,event_t const *const e);



proTimer_event_status_t PROTIMER_PAUSE_HANDLER_ENTRY(proTimer_trace_t * const mobj,event_t const *const e);
proTimer_event_status_t PROTIMER_PAUSE_HANDLER_EXIT(proTimer_trace_t * const mobj,event_t const *const e);
proTimer_event_status_t PROTIMER_PAUSE_HANDLER_INC_TIME(proTimer_trace_t * const mobj,event_t const *const e);
proTimer_event_status_t PROTIMER_PAUSE_HANDLER_DEC_TIME(proTimer_trace_t * const mobj,event_t const *const e);
proTimer_event_status_t PROTIMER_PAUSE_HANDLER_ABORT(proTimer_trace_t * const mobj,event_t const *const e);
proTimer_event_status_t PROTIMER_PAUSE_HANDLER_START_PAUSE(proTimer_trace_t * const mobj,event_t const *const e);

proTimer_event_status_t PROTIMER_STAT_HANDLER_ENTRY(proTimer_trace_t * const mobj,event_t const *const e);
proTimer_event_status_t PROTIMER_STAT_HANDLER_EXIT(proTimer_trace_t * const mobj,event_t const *const e);
proTimer_event_status_t PROTIMER_STAT_HANDLER_TICK(proTimer_trace_t * const mobj,event_t const *const e);

proTimer_event_status_t PROTIMER_COUNTDOWN_HANDLER_ENTRY(proTimer_trace_t * const mobj,event_t const *const e);
proTimer_event_status_t PROTIMER_COUNTDOWN_HANDLER_EXIT(proTimer_trace_t * const mobj,event_t const *const e);
proTimer_event_status_t PROTIMER_COUNTDOWN_HANDLER_START_PAUSE(proTimer_trace_t * const mobj,event_t const *const e);
proTimer_event_status_t PROTIMER_COUNTDOWN_HANDLER_ABORT(proTimer_trace_t * const mobj,event_t const *const e);
proTimer_event_status_t PROTIMER_COUNTDOWN_HANDLER_TICK(proTimer_trace_t * const mobj,event_t const *const e);


proTimer_event_status_t PROTIMER_SETTIMER_HANDLER_ENTRY(proTimer_trace_t * const mobj,event_t const *const e);
proTimer_event_status_t PROTIMER_SETTIMER_HANDLER_EXIT(proTimer_trace_t * const mobj,event_t const *const e);
proTimer_event_status_t PROTIMER_SETTIMER_HANDLER_INC_TIME(proTimer_trace_t * const mobj,event_t const *const e);
proTimer_event_status_t PROTIMER_SETTIMER_HANDLER_DEC_TIME(proTimer_trace_t * const mobj,event_t const *const e);
proTimer_event_status_t PROTIMER_SETTIMER_HANDLER_START_PAUSE(proTimer_trace_t * const mobj,event_t const *const e);
proTimer_event_status_t PROTIMER_SETTIMER_HANDLER_ABORT(proTimer_trace_t * const mobj,event_t const *const e);

proTimer_event_status_t PROTIMER_IDLE_HANDLER_ENTRY(proTimer_trace_t * const mobj,event_t const *const e);
proTimer_event_status_t PROTIMER_IDLE_HANDLER_EXIT(proTimer_trace_t * const mobj,event_t const *const e);
proTimer_event_status_t PROTIMER_IDLE_HANDLER_INC_TIME(proTimer_trace_t * const mobj,event_t const *const e);
proTimer_event_status_t PROTIMER_IDLE_HANDLER_START_PAUSE(proTimer_trace_t * const mobj,event_t const *const e);
proTimer_event_status_t PROTIMER_IDLE_HANDLER_TICK(proTimer_trace_t * const mobj,event_t const *const e);


#endif