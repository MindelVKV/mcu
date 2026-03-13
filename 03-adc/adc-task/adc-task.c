#include "adc-task.h"
#include "hardware/adc.h"
#include "pico/stdlib.h"
#include <stdio.h>

// Константы для АЦП (внешний пин)
#define ADC_GPIO_PIN 26      // GPIO 26 (физический пин 31)
#define ADC_CHANNEL_GPIO 0    // Канал АЦП 0 соответствует GPIO 26

// Константы для датчика температуры
#define ADC_CHANNEL_TEMP 4    // Канал АЦП 4 соответствует встроенному датчику температуры
#define ADC_REF_VOLTAGE 3.3f  // Опорное напряжение 3.3 В
#define ADC_MAX_VALUE 4095.0f  // 12-битное АЦП (2^12 - 1)
#define TEMP_AT_27C 0.706f    // Напряжение при 27°C (из даташита)
#define TEMP_SLOPE 0.001721f   // Изменение напряжения на градус Цельсия (из даташита)

// Константы для телеметрии
#define ADC_TASK_MEAS_PERIOD_US 100000  // Период измерений 100 мс (100 000 мкс)

// Глобальные переменные состояния
static adc_task_state_t adc_state = ADC_TASK_STATE_IDLE;
static uint64_t last_measure_time_us = 0;

void adc_task_init(void) {
    // Инициализация периферийного модуля АЦП
    adc_init();
    
    // Инициализация GPIO вывода для работы с АЦП (внешний пин)
    adc_gpio_init(ADC_GPIO_PIN);
    
    // Включение встроенного датчика температуры
    adc_set_temp_sensor_enabled(true);
    
    printf("ADC task initialized (GPIO26 and temperature sensor)\n");
}

void adc_task_set_state(adc_task_state_t state) {
    adc_state = state;
    
    if (state == ADC_TASK_STATE_RUN) {
        // При запуске сбрасываем время последнего измерения
        last_measure_time_us = time_us_64();
        printf("Telemetry started\n");
    } else {
        printf("Telemetry stopped\n");
    }
}

float adc_task_measure_voltage(void) {
    // Выбор канала АЦП для измерения (внешний пин)
    adc_select_input(ADC_CHANNEL_GPIO);
    
    // Запуск измерения и получение значения в отсчётах (12 бит)
    uint16_t voltage_counts = adc_read();
    
    // Преобразование отсчётов в вольты
    float voltage_V = (voltage_counts * ADC_REF_VOLTAGE) / ADC_MAX_VALUE;
    
    return voltage_V;
}

float adc_task_measure_temperature(void) {
    // Выбор канала АЦП для измерения (встроенный датчик температуры)
    adc_select_input(ADC_CHANNEL_TEMP);
    
    // Небольшая задержка для стабилизации (рекомендуется из даташита)
    sleep_us(10);
    
    // Запуск измерения и получение значения в отсчётах
    uint16_t temp_counts = adc_read();
    
    // Преобразование отсчётов в вольты
    float temp_V = (temp_counts * ADC_REF_VOLTAGE) / ADC_MAX_VALUE;
    
    // Преобразование напряжения в температуру (формула из даташита)
    float temp_C = 27.0f - (temp_V - TEMP_AT_27C) / TEMP_SLOPE;
    
    return temp_C;
}

void adc_task_handle(void) {
    // Проверяем, находимся ли в состоянии RUN
    if (adc_state != ADC_TASK_STATE_RUN) {
        return;
    }
    
    // Получаем текущее время в микросекундах
    uint64_t now_us = time_us_64();
    
    // Проверяем, прошло ли достаточно времени для нового измерения
    if (now_us - last_measure_time_us >= ADC_TASK_MEAS_PERIOD_US) {
        // Обновляем время последнего измерения
        last_measure_time_us = now_us;
        
        // Измеряем напряжение и температуру
        float voltage_V = adc_task_measure_voltage();
        float temp_C = adc_task_measure_temperature();
        
        // Выводим в формате: "voltage temp\n"
        printf("%f %f\n", voltage_V, temp_C);
    }
}