# Core library
add_library(echo_plusplus_core STATIC
    core/engine.cpp
    audio/processor.cpp
    audio/features.cpp
    inference/model_loader.cpp
    utils/logging.cpp
)

# Basic includes
target_include_directories(echo_plusplus_core PUBLIC
    ${CMAKE_SOURCE_DIR}/include
)

# PortAudio
if(PORTAUDIO_FOUND)
    target_include_directories(echo_plusplus_core PUBLIC ${PORTAUDIO_INCLUDE_DIRS})
    target_link_libraries(echo_plusplus_core PUBLIC ${PORTAUDIO_LIBRARIES})
    target_compile_definitions(echo_plusplus_core PUBLIC HAVE_PORTAUDIO=1)
endif()

# ONNX Runtime (optional)
if(USE_ONNXRUNTIME AND ONNXRUNTIME_LIB)
    target_include_directories(echo_plusplus_core PUBLIC ${ONNXRUNTIME_INCLUDE_DIRS})
    target_link_libraries(echo_plusplus_core PUBLIC ${ONNXRUNTIME_LIB})
    target_compile_definitions(echo_plusplus_core PUBLIC HAVE_ONNXRUNTIME=1)
endif()

# Threads
target_link_libraries(echo_plusplus_core PUBLIC Threads::Threads)

# Metal support
if(USE_METAL AND APPLE AND METAL_FRAMEWORK)
    target_sources(echo_plusplus_core PRIVATE
        metal/metal_context.cpp
        metal/compute_pipeline.cpp
    )
    target_link_libraries(echo_plusplus_core PUBLIC
        ${METAL_FRAMEWORK}
        ${METALKIT_FRAMEWORK}
        ${METALPERFORMANCESHADERS_FRAMEWORK}
    )
    target_compile_definitions(echo_plusplus_core PUBLIC HAVE_METAL=1)
endif()

# Main executable
add_executable(echo_plusplus main.cpp)
target_link_libraries(echo_plusplus PRIVATE echo_plusplus_core)