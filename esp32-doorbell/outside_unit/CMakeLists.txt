

# ESP32-Camera example CMake project

idf_version: 5.0

# Set the component name
component_add_dependencies(esp32-camera-example main)

# Include necessary components
component_include_dirs(esp32-camera-example public)

# Add source files
component_src_files(
    src/main.cpp
    src/camera.cpp
    src/webserver.cpp
    src/audio.cpp
)
