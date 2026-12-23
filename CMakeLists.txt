cmake_minimum_required(VERSION 3.25.0)

project(TCC C)

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED TRUE)

set(AppName TCC)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/app )


if (MSVC)
    # /utf-8: исходники в UTF-8 без BOM, без флага MSVC читает их в кодировке системы
    add_compile_options(/O2 /experimental:c11atomics /utf-8)
endif()

find_package(OpenGL REQUIRED)

# Для таймера и/или ui
add_subdirectory(third_party/SDL)

# Все .c из TCC/ подхватываются сами: новый файл сюда дописывать не нужно
set(LibName TCC_lib)
file(GLOB_RECURSE TCC_SOURCES CONFIGURE_DEPENDS ${CMAKE_SOURCE_DIR}/TCC/*.c)
# Черновик на OpenGL, требует GLEW
list(FILTER TCC_SOURCES EXCLUDE REGEX "TCC_compute_shader\\.c$")

add_library(${LibName} STATIC ${TCC_SOURCES})
target_include_directories(${LibName} PUBLIC ${CMAKE_SOURCE_DIR})
target_link_libraries(${LibName} PUBLIC SDL2)

add_executable(${AppName} main.c)
target_link_libraries(${AppName} PRIVATE ${LibName})

# Каждый tests/test_*.c собирается в отдельную программу и запускается через ctest
enable_testing()
file(GLOB TCC_TESTS CONFIGURE_DEPENDS ${CMAKE_SOURCE_DIR}/tests/test_*.c)
foreach(TestSource ${TCC_TESTS})
    get_filename_component(TestName ${TestSource} NAME_WE)
    add_executable(${TestName} ${TestSource})
    target_link_libraries(${TestName} PRIVATE ${LibName})
    add_test(NAME ${TestName} COMMAND ${TestName})
endforeach()

# GLEW нужен только для TCC_compute_shader, который в сборку не входит;
# папки third_party/GLEW/build/cmake в репозитории нет
#add_subdirectory("third_party/GLEW/build/cmake")
#target_include_directories(${AppName} PRIVATE "third_party/GLEW/include")
#target_link_libraries(${AppName} PRIVATE GLEW)