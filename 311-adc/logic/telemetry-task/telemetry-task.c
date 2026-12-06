#include "telemetry-task.h"
#include "systime/systime.h"
#include "platform/platform.h"

// функция, которой задача отдаёт каждую запись
typedef void (*telemetry_task_callback_t)(const telemetry_record_t *record);

static telemetry_task_callback_t on_record_callback;
static telemetry_state_t telemetry_state = TELEMETRY_STATE_IDLE;
static uint32_t telemetry_period_ms = 0;
static uint64_t last_record_us = 0;


void telemetry_task_init(telemetry_task_callback_t on_record) {
    // запомнить функцию для записей, состояние IDLE
    on_record_callback = on_record;
    telemetry_state = TELEMETRY_STATE_IDLE;
}

// вызывается на каждой итерации суперцикла, не ждёт
void telemetry_task_handle(void){
    switch (telemetry_state) {
        case TELEMETRY_STATE_IDLE:
            break;
        case TELEMETRY_STATE_RUN:
            if (systime_period_elapsed(&last_record_us, telemetry_period_ms * 1000)) {
                telemetry_record_t record;
                record.time_us = systime_us();
                record.voltage_v = platform_voltage_read();
                record.temp_c = platform_temp_read();
                on_record_callback(&record);
            }
            break;
    }
}
// false — период не принят
bool telemetry_task_start(uint32_t period_ms) {
    // период меньше 10 мс не принять,
    if (period_ms < 10) {
        return false;
    }
    // запомнить период, первую запись — на ближайшей итерации, состояние RUN
    telemetry_period_ms = period_ms;
    last_record_us = systime_us();
    telemetry_state = TELEMETRY_STATE_RUN;
    return true;
}
void telemetry_task_stop(void) {
    telemetry_state = TELEMETRY_STATE_IDLE;
}

telemetry_state_t telemetry_task_get_state(void){
    
    return telemetry_state;
}
uint32_t telemetry_task_get_period_ms(void) {
    return telemetry_period_ms;
}
