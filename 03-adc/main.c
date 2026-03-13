#include "pico/stdlib.h"
#include "stdio.h"
#include "stdio_task/stdio_task.h"
#include "protocol_task/protocol_task.h"
#include "led_task/led_task.h"
#include "main.h"
#include "adc-task/adc-task.h"

uint32_t read(uint32_t addr)
{
    return *(volatile uint32_t*)addr; 
}

void version_callback(const char* args) {
    printf("device name: '%s', firmware version: %s\n", DEVICE_NAME, DEVICE_VRSN);
}

void led_on_callback(const char* args) 
{
    led_task_state_set(LED_STATE_ON);
    printf("LED ON\n");
}

void led_off_callback(const char* args) 
{
    led_task_state_set(LED_STATE_OFF);
    printf("LED OFF\n");
}

void led_blink_callback(const char* args) 
{
    led_task_state_set(LED_STATE_BLINK);
    printf("LED BLINK\n");
}

void led_blink_set_period_ms_callback(const char* args) 
{
    uint32_t period_ms = 0;
    sscanf(args, "%u", &period_ms); 
    if (period_ms == 0) 
    {
        printf("error, period mast be > 0 \n");
        return;
    }
    led_task_set_blink_period_ms(period_ms);
    printf("period has been changed \n");
}

void get_adc_callback(const char* args) {
    float voltage = adc_task_measure_voltage();
    printf("%f\n", voltage);  
}

void get_temp_callback(const char* args) {
    float temperature = adc_task_measure_temperature();
    printf("%f\n", temperature);  
}

// НОВЫЕ ФУНКЦИИ ТЕЛЕМЕТРИИ - РАСПОЛОЖЕНЫ ПРАВИЛЬНО
void tm_start_callback(const char* args) {
    adc_task_set_state(ADC_TASK_STATE_RUN);
}

void tm_stop_callback(const char* args) {
    adc_task_set_state(ADC_TASK_STATE_IDLE);
}

void help_callback(const char* args)
{
    printf("\nAvailable commands:\n");
    printf("--------------------\n");
    help_handle();
    printf("--------------------\n");
}

void mem_callback(const char* args)
{
    uint32_t addr;

    if (sscanf(args, "%x", &addr) == 1)
    {  
        printf("addr: 0x%08x -> value: 0x%08x (%u)\n", addr, read(addr), read(addr));
    } 
    else 
    {
        printf("Usage: mem <hex_address>\n");
        printf("Example: mem 20001000\n");
        return;
    }
}

void wmem_callback(const char* args)
{
    uint32_t addr, value;
    if (sscanf(args, "%x %x", &addr, &value) == 2)
    {  
        *(volatile uint32_t*)addr = value;
        printf(" in addr: 0x%08x -> new value: 0x%08x (%u)\n", addr, value, value);
    } 
    else 
    {
        printf("error\n");
        return;
    }
}

api_t device_api[] =
{
    {"version", version_callback, "get device name and firmware version"},
    {"on", led_on_callback, "switch on LED"},
    {"off", led_off_callback, "switch of LED"},
    {"blink", led_blink_callback, "blink"},
    {"set_period", led_blink_set_period_ms_callback, "change period of LED blinking"},
    {"mem", mem_callback, "reading ptr adress"},
    {"wmem", wmem_callback, "Writes a new value to the specified address wmem(adress, value)"},
    {"help", help_callback, "print discribtion of commands"},
    {"get_adc", get_adc_callback, "measure voltage on GPIO 26"},
    {"get_temp", get_temp_callback, "measure RP2040 internal temperature"},
    {"tm_start", tm_start_callback, "start telemetry (continuous measurements)"},
    {"tm_stop", tm_stop_callback, "stop telemetry"},
    {NULL, NULL, NULL},
};

int main()
{
    stdio_task_init();
    stdio_init_all();
    protocol_task_init(device_api);
    led_task_init();
    adc_task_init();
    
    while(1) 
    {
        protocol_task_handle(stdio_task_handle());
        led_task_handle();
        adc_task_handle();
    }
}