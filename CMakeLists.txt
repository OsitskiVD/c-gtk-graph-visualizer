cmake_minimum_required(VERSION 3.10)
project(MyGTKApp C)

# Генерация базы путей для VS Code IntelliSense
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Поиск утилиты pkg-config
find_package(PkgConfig REQUIRED)

# Поиск GTK+ 3.0 без использования флага IMPORTED_TARGET
pkg_check_modules(GTK REQUIRED gtk+-3.0)

# Объявление исполняемого файла
add_executable(app
    src/connect.c
    src/connect.h
    src/const.h
    src/draw.c
    src/draw.h
    src/main.c
    src/prim.c
    src/prim.h
    src/queue.c
    src/queue.h
    src/table.h
    src/vertex.h
)

# Ручное добавление путей заголовочных файлов к проекту
target_include_directories(app PRIVATE ${GTK_INCLUDE_DIRS})

# Ручное добавление флагов компиляции к проекту
target_compile_options(app PRIVATE ${GTK_CFLAGS_OTHER})

# Линковка библиотек GTK
target_link_libraries(app PRIVATE ${GTK_LIBRARIES} m)

# Линковка директорий библиотек (необходима для некоторых систем)
target_link_directories(app PRIVATE ${GTK_LIBRARY_DIRS})

