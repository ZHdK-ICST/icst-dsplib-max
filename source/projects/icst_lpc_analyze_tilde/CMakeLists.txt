include(${CMAKE_CURRENT_SOURCE_DIR}/../../min-api/script/min-pretarget.cmake)

include_directories(SYSTEM "${C74_INCLUDES}")

set(SOURCE_FILES
    ${PROJECT_NAME}.cpp
)

add_library(${PROJECT_NAME} MODULE ${SOURCE_FILES})

target_link_libraries(${PROJECT_NAME} PRIVATE icst::dsp)

if (APPLE OR CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(${PROJECT_NAME} PRIVATE -Wall -Wextra)
endif ()

include(${CMAKE_CURRENT_SOURCE_DIR}/../../min-api/script/min-posttarget.cmake)

set(C74_MIN_API_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../../min-api")
include(${C74_MIN_API_DIR}/test/min-object-unittest.cmake)

if (TARGET ${PROJECT_NAME}_test)
    target_link_libraries(${PROJECT_NAME}_test PRIVATE icst::dsp)
    if (APPLE OR CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
        target_compile_options(${PROJECT_NAME}_test PRIVATE -Wall -Wextra)
    endif ()
endif ()
