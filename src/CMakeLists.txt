# Core library
add_library(echo_plusplus_core STATIC
    core/engine.cpp
    audio/processor.cpp
    audio/features.cpp
    inference/model_loader.cpp
    utils/logging.cpp
)

target_include_directories(echo_plusplus_core PUBLIC
    ${CMAKE_SOURCE_DIR}/include
    ${ONNXRUNTIME_INCLUDE_DIRS}
    ${PORTAUDIO_INCLUDE_DIRS}
)

target_link_libraries(echo_plusplus_core PUBLIC
    ${ONNXRUNTIME_LIB}
    ${PORTAUDIO_LIBRARIES}
    Threads::Threads
)

if(USE_METAL AND APPLE)
    target_sources(echo_plusplus_core PRIVATE
        metal/metal_context.cpp
        metal/compute_pipeline.cpp
    )
    target_link_libraries(echo_plusplus_core PUBLIC
        ${METAL_FRAMEWORK}
        ${METALKIT_FRAMEWORK}
        ${METALPERFORMANCESHADERS_FRAMEWORK}
    )
endif()

# Main executable for testing
add_executable(echo_plusplus main.cpp)
target_link_libraries(echo_plusplus PRIVATE echo_plusplus_core)
