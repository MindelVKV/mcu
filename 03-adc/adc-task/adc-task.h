#ifndef ADC_TASK_H
#define ADC_TASK_H

#include <stdint.h>
#include <stdbool.h>

// Состояния модуля телеметрии
typedef enum
{
    ADC_TASK_STATE_IDLE = 0,
    ADC_TASK_STATE_RUN = 1,
} adc_task_state_t;

// Прототип функции инициализации модуля adc-task
void adc_task_init(void);

// Прототип функции измерения напряжения
float adc_task_measure_voltage(void);

// Прототип функции измерения температуры
float adc_task_measure_temperature(void);

// Прототип функции обработчика (должна вызываться в главном цикле)
void adc_task_handle(void);

// Прототип функции для смены состояния
void adc_task_set_state(adc_task_state_t state);

#endif // ADC_TASK_H