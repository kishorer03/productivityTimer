#include "main.h"

void PROTIMER_INIT(proTimer_trace_t *const mobj){
    mobj->pro_time = 0;
    mobj->curr_state = IDLE;
    event_t e;
    e.sig = ENTRY;
    ((fun_ptr_t)(mobj->state_table[MAX_EVENTS*(mobj->curr_state) + e.sig]))(mobj,&e);
}

proTimer_event_status_t PROTIMER_STAT_HANDLER_ENTRY(proTimer_trace_t * const mobj,event_t const *const e){
    DISPLAY_TIME(mobj->pro_time);
    DISPLAY_MSG("PRODUCTIVITY...");
    return EVENT_FINISHED;
}

proTimer_event_status_t PROTIMER_STAT_HANDLER_EXIT(proTimer_trace_t * const mobj,event_t const *const e){
    DISPLAY_CLR();
    return EVENT_FINISHED;
}

proTimer_event_status_t PROTIMER_STAT_HANDLER_TICK(proTimer_trace_t * const mobj,event_t const *const e){
    if(((Tick_event_t*)(e))->val == 10){
        mobj->curr_state = IDLE;
        ((Tick_event_t*)(e))->val = 0;
        return EVENT_TRANSITION;
    }
    return EVENT_FINISHED;
}

proTimer_event_status_t PROTIMER_PAUSE_HANDLER_ENTRY(proTimer_trace_t * const mobj,event_t const *const e){
DISPLAY_TIME(mobj->curr_time);
            DISPLAY_MSG("PAUSED");
            return EVENT_FINISHED;
}
proTimer_event_status_t PROTIMER_PAUSE_HANDLER_EXIT(proTimer_trace_t * const mobj,event_t const *const e){
            DISPLAY_CLR();
            return EVENT_FINISHED;
}
proTimer_event_status_t PROTIMER_PAUSE_HANDLER_INC_TIME(proTimer_trace_t * const mobj,event_t const *const e){
            mobj->curr_state = SET_TIMER;
            mobj->curr_time += 60;
            return EVENT_TRANSITION;
}
proTimer_event_status_t PROTIMER_PAUSE_HANDLER_DEC_TIME(proTimer_trace_t * const mobj,event_t const *const e){
            mobj->curr_state = SET_TIMER;
            if(mobj->curr_time>=60){
                mobj->curr_time -= 60;  
            }else{
                mobj->curr_time = 0;
            }
            return EVENT_TRANSITION;
}
proTimer_event_status_t PROTIMER_PAUSE_HANDLER_ABORT(proTimer_trace_t * const mobj,event_t const *const e){
            mobj->curr_state = IDLE;
            return EVENT_TRANSITION;
}
proTimer_event_status_t PROTIMER_PAUSE_HANDLER_START_PAUSE(proTimer_trace_t * const mobj,event_t const *const e){
            mobj->curr_state = COUNTDOWN;
            return EVENT_TRANSITION;
}

proTimer_event_status_t PROTIMER_COUNTDOWN_HANDLER_ENTRY(proTimer_trace_t * const mobj,event_t const *const e){
            DISPLAY_TIME(mobj->curr_time);
            return EVENT_FINISHED;
}
proTimer_event_status_t PROTIMER_COUNTDOWN_HANDLER_EXIT(proTimer_trace_t * const mobj,event_t const *const e){
            DISPLAY_CLR();
            mobj->pro_time += mobj->elap_time;
            mobj->elap_time = 0;
            return EVENT_FINISHED;
}
proTimer_event_status_t PROTIMER_COUNTDOWN_HANDLER_START_PAUSE(proTimer_trace_t * const mobj,event_t const *const e){
            mobj->curr_state = PAUSE;
            return EVENT_TRANSITION;
}
proTimer_event_status_t PROTIMER_COUNTDOWN_HANDLER_ABORT(proTimer_trace_t * const mobj,event_t const *const e){
            mobj->curr_state = IDLE;
            return EVENT_TRANSITION;
}
proTimer_event_status_t PROTIMER_COUNTDOWN_HANDLER_TICK(proTimer_trace_t * const mobj,event_t const *const e){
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

proTimer_event_status_t PROTIMER_SETTIMER_HANDLER_ENTRY(proTimer_trace_t * const mobj,event_t const *const e){
            DISPLAY_TIME(mobj->curr_time);
            return EVENT_FINISHED;

}
proTimer_event_status_t PROTIMER_SETTIMER_HANDLER_EXIT(proTimer_trace_t * const mobj,event_t const *const e){
            DISPLAY_CLR();
            return EVENT_FINISHED;
}
proTimer_event_status_t PROTIMER_SETTIMER_HANDLER_INC_TIME(proTimer_trace_t * const mobj,event_t const *const e){
            mobj->curr_time += 60;
            DISPLAY_TIME(mobj->curr_time);
            return EVENT_FINISHED;
}
proTimer_event_status_t PROTIMER_SETTIMER_HANDLER_DEC_TIME(proTimer_trace_t * const mobj,event_t const *const e){
                if(mobj->curr_time>=60){
                mobj->curr_time -= 60;
            }else{
                mobj->curr_time = 0;
            }
            DISPLAY_TIME(mobj->curr_time);
            return EVENT_FINISHED;
}
proTimer_event_status_t PROTIMER_SETTIMER_HANDLER_START_PAUSE(proTimer_trace_t * const mobj,event_t const *const e){
            if(mobj->curr_time >= 60){
                mobj->curr_state = COUNTDOWN;
                return EVENT_TRANSITION;
            }
            return EVENT_FINISHED;
}
proTimer_event_status_t PROTIMER_SETTIMER_HANDLER_ABORT(proTimer_trace_t * const mobj,event_t const *const e){
            mobj->curr_state = IDLE;
            return EVENT_TRANSITION;
}


proTimer_event_status_t PROTIMER_IDLE_HANDLER_ENTRY(proTimer_trace_t * const mobj,event_t const *const e){
            mobj->curr_time = 0;
            mobj->elap_time = 0;
            DISPLAY_TIME(mobj->curr_time);
            DISPLAY_MSG("SET TIME");
            return EVENT_FINISHED;
}
proTimer_event_status_t PROTIMER_IDLE_HANDLER_EXIT(proTimer_trace_t * const mobj,event_t const *const e){
            DISPLAY_CLR();
            return EVENT_FINISHED;
}
proTimer_event_status_t PROTIMER_IDLE_HANDLER_INC_TIME(proTimer_trace_t * const mobj,event_t const *const e){
            mobj->curr_state = SET_TIMER;
            mobj->curr_time += 60;
            return EVENT_TRANSITION;
}
proTimer_event_status_t PROTIMER_IDLE_HANDLER_START_PAUSE(proTimer_trace_t * const mobj,event_t const *const e){
            mobj->curr_state = STAT;
            return EVENT_TRANSITION;
}
proTimer_event_status_t PROTIMER_IDLE_HANDLER_TICK(proTimer_trace_t * const mobj,event_t const *const e){
            if(((Tick_event_t*)e)->val == 10){
                DO_BEEP();
                ((Tick_event_t*)e)->val = 0;
            }
            return EVENT_FINISHED;
}


void DO_BEEP(){
    tone(BUZZER_PIN, 1000, 500);
}