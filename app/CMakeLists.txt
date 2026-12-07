add_library(app_core
    core/src/vehicle_state.cpp
    core/src/signal_receiver.cpp
)
target_include_directories(app_core PUBLIC core/include)

if(MSVC)
    target_compile_options(app_core PRIVATE /W4 /permissive-)
else()
    target_compile_options(app_core PRIVATE -Wall -Wextra -Wpedantic)
endif()

add_subdirectory(tests)

qt_add_executable(infotainment_app
    ui/main.cpp
)
target_link_libraries(infotainment_app PRIVATE app_core Qt6::Widgets)

# Copy the Qt DLLs next to the .exe after each build, so it runs on Windows
if(WIN32)
    add_custom_command(TARGET infotainment_app POST_BUILD
        COMMAND Qt6::windeployqt --no-translations --no-compiler-runtime
                $<TARGET_FILE:infotainment_app>
    )
endif()