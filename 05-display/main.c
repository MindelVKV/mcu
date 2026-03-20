#include "pico/stdlib.h"
#include "stdio.h"
#include "hardware/spi.h"
#include "stdio_task/stdio_task.h"
#include "protocol_task/protocol_task.h"
#include "led_task/led_task.h"
#include "main.h"
#include "ili9341-driver.h"
#include "ili9341-display.h" 
#include "ili9341-font.h"     
#include "ili9341-display.h"

#define ILI9341_PIN_MISO 4
#define ILI9341_PIN_CS   10
#define ILI9341_PIN_SCK   6
#define ILI9341_PIN_MOSI  7
#define ILI9341_PIN_DC    8
#define ILI9341_PIN_RESET 9


static ili9341_display_t ili9341_display = {0};


void rp2040_spi_write(const uint8_t *data, uint32_t size)
{
    spi_write_blocking(spi0, data, size);
}

void rp2040_spi_read(uint8_t *buffer, uint32_t length)
{
    spi_read_blocking(spi0, 0, buffer, length);
}

void rp2040_gpio_cs_write(bool level)
{
    gpio_put(ILI9341_PIN_CS, level);
}

void rp2040_gpio_dc_write(bool level)
{
    gpio_put(ILI9341_PIN_DC, level);
}

void rp2040_gpio_reset_write(bool level)
{
    gpio_put(ILI9341_PIN_RESET, level);
}

void rp2040_delay_ms(uint32_t ms)
{
    sleep_ms(ms);
}

uint32_t read(uint32_t addr)
{
    return *(volatile uint32_t*)addr;
}

void version_callback(const char* args) 
{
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
        printf("error, period must be > 0 \n");
        return;
    }
    led_task_set_blink_period_ms(period_ms);
    printf("period has been changed \n");
}

void help_callback(const char* args)
{
    printf("\nAvailable commands:\n");
    printf("--------------------\n");
    help_handle();
    printf("--------------------\n");
}

void disp_screen_callback(const char* args)
{
	uint32_t c = 0;
	int result = sscanf(args, "%x", &c);
	
	uint16_t color = COLOR_BLACK;
	
	if (result == 1)
	{
		color = RGB888_2_RGB565(c);
	}
	
	ili9341_fill_screen(&ili9341_display, color);
}


void disp_px_callback(const char* args)
{
    uint32_t x = 0, y = 0, c = 0;
    int result = sscanf(args, "%u %u %x", &x, &y, &c);
    
    uint16_t color = COLOR_WHITE; 
    
    if (result == 3)
    {
        color = RGB888_2_RGB565(c);
        ili9341_draw_pixel(&ili9341_display, x, y, color);
        
    }
    else if (result == 2)
    {
        
        ili9341_draw_pixel(&ili9341_display, x, y, color);
        
    }
    
}

void disp_line_callback(const char* args)
{
    uint32_t x0 = 0, y0 = 0, x1 = 0, y1 = 0, c = 0;
    int result = sscanf(args, "%u %u %u %u %x", &x0, &y0, &x1, &y1, &c);
    
    if (result == 5)
    {
        uint16_t color = RGB888_2_RGB565(c);
        ili9341_draw_line(&ili9341_display, x0, y0, x1, y1, color);
    }
    else
    {
        printf ("Всё сломалось");
    }
}

void disp_rect_callback(const char* args)
{
    uint32_t x = 0, y = 0, w = 0, h = 0, c = 0;
    int result = sscanf(args, "%u %u %u %u %x", &x, &y, &w, &h, &c);
    
    if (result == 5)
    {
        uint16_t color = RGB888_2_RGB565(c);
        ili9341_draw_rect(&ili9341_display, x, y, w, h, color);
    
    }
    else
    {
        printf ("Всё сломалось");
    }
}

void disp_frect_callback(const char* args)
{
    uint32_t x = 0, y = 0, w = 0, h = 0, c = 0;
    int result = sscanf(args, "%u %u %u %u %x", &x, &y, &w, &h, &c);
    
    if (result == 5)
    {
        uint16_t color = RGB888_2_RGB565(c);
        ili9341_draw_filled_rect(&ili9341_display, x, y, w, h, color);
        
    }
    else
    {
        printf ("Всё сломалось");
    }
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
    {"off", led_off_callback, "switch off LED"},
    {"blink", led_blink_callback, "blink"},
    {"set_period", led_blink_set_period_ms_callback, "change period of LED blinking"},
    {"mem", mem_callback, "reading ptr address"},
    {"wmem", wmem_callback, "Writes a new value to the specified address wmem(address, value)"},
    {"help", help_callback, "print description of commands"},
    {"disp_screen", disp_screen_callback, "print description of commands"},
    {"disp_px", disp_px_callback, "pixel"},
    {"disp_line", disp_line_callback, "line"},
    {"disp_rect", disp_rect_callback, "prymougolnic"},
    {"disp_frect", disp_frect_callback, "frect"},
    
    {NULL, NULL, NULL},
};

int main()
{
    
    stdio_init_all();
    
    
    spi_init(spi0, 62500000);
    
    
    gpio_set_function(ILI9341_PIN_MISO, GPIO_FUNC_SPI);
    gpio_set_function(ILI9341_PIN_MOSI, GPIO_FUNC_SPI);
    gpio_set_function(ILI9341_PIN_SCK, GPIO_FUNC_SPI);
    
  
    gpio_init(ILI9341_PIN_CS);
    gpio_init(ILI9341_PIN_DC);
    gpio_init(ILI9341_PIN_RESET);
    
    
    gpio_set_dir(ILI9341_PIN_CS, GPIO_OUT);
    gpio_set_dir(ILI9341_PIN_DC, GPIO_OUT);
    gpio_set_dir(ILI9341_PIN_RESET, GPIO_OUT);
    
   
    gpio_put(ILI9341_PIN_CS, 1);     
    gpio_put(ILI9341_PIN_DC, 0);      
    gpio_put(ILI9341_PIN_RESET, 0);    
    
    
    ili9341_hal_t ili9341_hal = {0};
    ili9341_hal.spi_write = rp2040_spi_write;
    ili9341_hal.spi_read = rp2040_spi_read;
    ili9341_hal.gpio_cs_write = rp2040_gpio_cs_write;
    ili9341_hal.gpio_dc_write = rp2040_gpio_dc_write;
    ili9341_hal.gpio_reset_write = rp2040_gpio_reset_write;
    ili9341_hal.delay_ms = rp2040_delay_ms;
    
    
    ili9341_init(&ili9341_display, &ili9341_hal);
    
    
    ili9341_set_rotation(&ili9341_display, ILI9341_ROTATION_90);
    
   
    
    ili9341_fill_screen(&ili9341_display, COLOR_BLACK);
    sleep_ms(300);  
    
    
    ili9341_draw_filled_rect(&ili9341_display, 10, 10, 100, 60, COLOR_RED);
    ili9341_draw_filled_rect(&ili9341_display, 120, 10, 100, 60, COLOR_GREEN);
    ili9341_draw_filled_rect(&ili9341_display, 230, 10, 80, 60, COLOR_BLUE);
    
    
    ili9341_draw_rect(&ili9341_display, 10, 90, 300, 80, COLOR_WHITE);
    
    
    ili9341_draw_line(&ili9341_display, 0, 0, 319, 239, COLOR_YELLOW);
    ili9341_draw_line(&ili9341_display, 319, 0, 0, 239, COLOR_CYAN);
    
    
    ili9341_draw_text(&ili9341_display, 20, 100, "Hello, ILI9341!", &jetbrains_font, COLOR_WHITE, COLOR_BLACK);
    
    
    ili9341_draw_text(&ili9341_display, 20, 116, "RP2040 / Pico SDK", &jetbrains_font, COLOR_YELLOW, COLOR_BLACK);
    
   
    stdio_task_init();
    protocol_task_init(device_api);
    led_task_init();
    
    printf("\n--- Display ILI9341 Demo Started ---\n");
    printf("Type 'help' for available commands\n\n");
    
   
    while(1) 
    {
        protocol_task_handle(stdio_task_handle());
        led_task_handle();
    }
}