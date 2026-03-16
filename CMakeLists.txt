cmake_minimum_required(VERSION 3.15)
project(AttendanceSystem VERSION 1.0)

set(CMAKE_CXX_STANDARD 17)
add_definitions(-D_UNICODE -DUNICODE)

include_directories(include)

# 모든 소스 수집
file(GLOB_RECURSE SOURCES "src/*.cpp" "main.cpp")

# ❗ OpenXLSX 에러 방지를 위해 ExcelParser.cpp를 빌드에서 제외
list(FILTER SOURCES EXCLUDE REGEX "ExcelParser.cpp")

add_executable(${PROJECT_NAME} ${SOURCES})

# 라이브러리 링크 (필요한 것만)
target_link_libraries(${PROJECT_NAME} PRIVATE atls ole32 oleaut32)

add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different "${CMAKE_SOURCE_DIR}/config.json" "$<TARGET_FILE_DIR:${PROJECT_NAME}>/config.json")