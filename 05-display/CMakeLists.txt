# Требуем минимальную версию cmake
cmake_minimum_required(VERSION 3.15)

# Задаем параметр с используемой платой и микроконтроллером
set(PICO_BOARD pico)
set(PICO_PLATFORM rp2040)

# Добавляем файл, подтягивающий Pico SDK
include(pico_sdk_import.cmake)

# Создаем проект
project(05-display)

# Инициализация Pico SDK
pico_sdk_init()

# Путь к библиотеке ili9341-driver
set(ILI9341_DRIVER_PATH ${CMAKE_CURRENT_SOURCE_DIR}/libs/ili9341-driver)

# Добавляем поддиректорию с библиотекой
add_subdirectory(${ILI9341_DRIVER_PATH} ili9341_driver_build)

# Добавляем в проект файлы с исходным кодом
add_executable(${PROJECT_NAME}
    ${CMAKE_CURRENT_SOURCE_DIR}/main.c
    ${CMAKE_CURRENT_SOURCE_DIR}/stdio_task/stdio_task.c
    ${CMAKE_CURRENT_SOURCE_DIR}/protocol_task/protocol_task.c
    ${CMAKE_CURRENT_SOURCE_DIR}/led_task/led_task.c
)

# Указываем на какие библиотеки ссылается наш код
target_link_libraries(${PROJECT_NAME}
    pico_stdlib
    hardware_spi     
    ili9341
)

# Указываем файл линкер скрипта
pico_set_linker_script(${PROJECT_NAME} ${CMAKE_CURRENT_SOURCE_DIR}/memmap_rp2040.ld)

# Для работы через COM порт
pico_enable_stdio_uart(${PROJECT_NAME} 0)
pico_enable_stdio_usb(${PROJECT_NAME} 1)

# Добавляем задачи генерации бинарника
pico_add_extra_outputs(${PROJECT_NAME})