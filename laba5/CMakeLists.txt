cmake_minimum_required(VERSION 3.10)
project(laba5 C)

# Устанавливаем стандарт C
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

# Добавляем исполняемый файл из всех исходных файлов
add_executable(laba5
    main.c
    header.c
)

# Подключаем математическую библиотеку
target_link_libraries(laba5 m)