add_executable(${PROJECT_NAME}
    main.cpp
    BaseDevice.cpp
    SmartLight.cpp
    SmartThermostat.cpp
)

target_include_directories(${PROJECT_NAME}
    PRIVATE
        ${PROJECT_SOURCE_DIR}/include
)