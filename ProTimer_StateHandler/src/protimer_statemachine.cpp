#include "main.h"

#define IDLE        &PROTIMER_IDLE_HANDLER
#define SET_TIMER   &PROTIMER_SETTIMER_HANDLER
#define STAT        &PROTIMER_STAT_HANDLER
#define COUNTDOWN   &PROTIMER_COUNTDOWN_HANDLER
#define PAUSE       &PROTIMER_PAUSE_HANDLER

void PROTIMER_INIT(proTimer_trace_t *const mobj){
    mobj->pro_time = 0;
    event_t e;
    e.sig = ENTRY;
    mobj->curr_state = IDLE;
    (*mobj->curr_state)(mobj,&e);
}

proTimer_event_status_t PROTIMER_STAT_HANDLER(proTimer_trace_t * const mobj,event_t const *const e){
    switch(e->sig){
        case ENTRY:
            DISPLAY_TIME(mobj->pro_time);
            DISPLAY_MSG("PRODUCTIVITY...");
            return EVENT_FINISHED;
        
        case EXIT:
            DISPLAY_CLR();
            return EVENT_FINISHED;

        case TICK:
            if(((Tick_event_t*)(e))->val == 10){
                mobj->curr_state = IDLE;
                ((Tick_event_t*)(e))->val = 0;
                return EVENT_TRANSITION;
            }
            return EVENT_FINISHED;
    }

    return EVENT_IGNORED;
}

proTimer_event_status_t PROTIMER_PAUSE_HANDLER(proTimer_trace_t * const mobj,event_t const *const e){
    switch(e->sig){
        case ENTRY:
            DISPLAY_TIME(mobj->curr_time);
            DISPLAY_MSG("PAUSED");
            return EVENT_FINISHED;

        case EXIT:
            DISPLAY_CLR();
            return EVENT_FINISHED;

        case INC_TIME:
            mobj->curr_state = SET_TIMER;
            mobj->curr_time += 60;
            return EVENT_TRANSITION;

        case DEC_TIME:
            mobj->curr_state = SET_TIMER;
            if(mobj->curr_time>=60){
                mobj->curr_time -= 60;  
            }else{
                mobj->curr_time = 0;
            }
            return EVENT_TRANSITION;

        case START_PAUSE:
            mobj->curr_state = COUNTDOWN;
            return EVENT_TRANSITION;

        case ABORT:
            mobj->curr_state = IDLE;
            return EVENT_TRANSITION;

    }

    return EVENT_IGNORED;
    

}

proTimer_event_status_t PROTIMER_COUNTDOWN_HANDLER(proTimer_trace_t * const mobj,event_t const *const e){
    switch(e->sig){
        case ENTRY:
            DISPLAY_TIME(mobj->curr_time);
            return EVENT_FINISHED;

        case EXIT:
            DISPLAY_CLR();
            mobj->pro_time += mobj->elap_time;
            mobj->elap_time = 0;
            return EVENT_FINISHED;

        case START_PAUSE:
            mobj->curr_state = PAUSE;
            return EVENT_TRANSITION;

        case ABORT:
            mobj->curr_state = IDLE;
            return EVENT_TRANSITION;

        case TICK:
            if(((Tick_event_t*)(e))->val == 10){
                mobj->curr_time -= 1;
                mobj->elap_time += 1;
                DISPLAY_TIME(mobj->curr_time);
                ((Tick_event_t*)(e))->val = 0;
                if(mobj->curr_time == 0){
                    mobj->curr_state = IDLE;
                    return EVENT_TRANSITION;
                }
            }
            return EVENT_FINISHED;
    }
    return EVENT_IGNORED;
}

proTimer_event_status_t PROTIMER_SETTIMER_HANDLER(proTimer_trace_t * const mobj,event_t const *const e){
    switch(e->sig){
        case ENTRY:
            DISPLAY_TIME(mobj->curr_time);
            return EVENT_FINISHED;

        case EXIT:
            DISPLAY_CLR();
            return EVENT_FINISHED;

        case INC_TIME:
            mobj->curr_time += 60;
            DISPLAY_TIME(mobj->curr_time);
            return EVENT_FINISHED;

        case DEC_TIME:
            if(mobj->curr_time>=60){
                mobj->curr_time -= 60;
            }else{
                mobj->curr_time = 0;
            }
            DISPLAY_TIME(mobj->curr_time);
            return EVENT_FINISHED;

        case START_PAUSE:
            if(mobj->curr_time >= 60){
                mobj->curr_state = COUNTDOWN;
                return EVENT_TRANSITION;
            }
            return EVENT_FINISHED;

        case ABORT:
            mobj->curr_state = IDLE;
            return EVENT_TRANSITION;
    }
    return EVENT_IGNORED;
}

proTimer_event_status_t PROTIMER_IDLE_HANDLER(proTimer_trace_t * const mobj,event_t const *const e){
    switch(e->sig){
        case ENTRY:
            mobj->curr_time = 0;
            mobj->elap_time = 0;
            DISPLAY_TIME(mobj->curr_time);
            DISPLAY_MSG("SET TIME");
            return EVENT_FINISHED;

        case EXIT:
            DISPLAY_CLR();
            return EVENT_FINISHED;

        case INC_TIME:
            mobj->curr_state = SET_TIMER;
            mobj->curr_time += 60;
            return EVENT_TRANSITION;

        case START_PAUSE:
            mobj->curr_state = STAT;
            return EVENT_TRANSITION;

        case TICK:
            if(((Tick_event_t*)e)->val == 10){
                DO_BEEP();
                ((Tick_event_t*)e)->val = 0;
            }
            return EVENT_FINISHED;
    }
    return EVENT_IGNORED;

}


void DO_BEEP(){
    tone(BUZZER_PIN, 1000, 500);
}