#### Option 1: Libraries with CMake Config Export (Recommended)

For non-ROS libraries that export CMake config files (like `jcs_driver`), use standard `find_package`:

**Non-ROS Library CMakeLists.txt:**
```cmake
cmake_minimum_required(VERSION 3.17)
project(my_library)

add_library(${PROJECT_NAME} STATIC src/foo.cpp)

target_include_directories(${PROJECT_NAME} PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

# Install library
install(TARGETS ${PROJECT_NAME}
    EXPORT ${PROJECT_NAME}Targets
    ARCHIVE DESTINATION lib
)

# Install headers
install(DIRECTORY include/
    DESTINATION include
    FILES_MATCHING PATTERN "*.h" PATTERN "*.hpp"
)

# Export targets
install(EXPORT ${PROJECT_NAME}Targets
    FILE ${PROJECT_NAME}Targets.cmake
    NAMESPACE ${PROJECT_NAME}::
    DESTINATION lib/cmake/${PROJECT_NAME}
)

# Create config file
include(CMakePackageConfigHelpers)
configure_package_config_file(
    ${CMAKE_CURRENT_SOURCE_DIR}/cmake/${PROJECT_NAME}Config.cmake.in
    ${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}Config.cmake
    INSTALL_DESTINATION lib/cmake/${PROJECT_NAME}
)

write_basic_package_version_file(
    ${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}ConfigVersion.cmake
    VERSION 1.0.0
    COMPATIBILITY SameMajorVersion
)

install(FILES
    ${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}Config.cmake
    ${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}ConfigVersion.cmake
    DESTINATION lib/cmake/${PROJECT_NAME}
)
```

**Create `cmake/my_libraryConfig.cmake.in`:**
```cmake
@PACKAGE_INIT@

include("${CMAKE_CURRENT_LIST_DIR}/@PROJECT_NAME@Targets.cmake")

set(@PROJECT_NAME@_INCLUDE_DIRS "${PACKAGE_PREFIX_DIR}/include")
set(@PROJECT_NAME@_LIBRARIES @PROJECT_NAME@::@PROJECT_NAME@)

check_required_components(@PROJECT_NAME@)
```

**ROS Package Usage:**
```cmake
# Find the library (CMAKE_PREFIX_PATH is set by build.sh)
find_package(my_library CONFIG REQUIRED)

# Link against it
target_link_libraries(your_target
    my_library::my_library
)
```

#### Option 2: Libraries Without Config Export

For non-ROS libraries that don't export CMake config files, create an IMPORTED target manually:

**Non-ROS Library CMakeLists.txt:**
```cmake
cmake_minimum_required(VERSION 3.17)
project(my_simple_lib)

add_library(${PROJECT_NAME} STATIC src/foo.cpp)

target_include_directories(${PROJECT_NAME} PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

# Install library
install(TARGETS ${PROJECT_NAME}
    ARCHIVE DESTINATION lib
)

# Install headers
install(DIRECTORY include/
    DESTINATION include
    FILES_MATCHING PATTERN "*.h" PATTERN "*.hpp"
)
```

**ROS Package Usage:**
```cmake
# Create an IMPORTED target manually
add_library(my_simple_lib::my_simple_lib STATIC IMPORTED)

# Set properties (paths are relative to CMAKE_PREFIX_PATH set by build.sh)
set_target_properties(my_simple_lib::my_simple_lib PROPERTIES
    IMPORTED_LOCATION "${CMAKE_PREFIX_PATH}/my_simple_lib/lib/libmy_simple_lib.a"
    INTERFACE_INCLUDE_DIRECTORIES "${CMAKE_PREFIX_PATH}/my_simple_lib/include"
)

# Link against it
target_link_libraries(your_target
    my_simple_lib::my_simple_lib
)
```

**Note:** Option 1 (with CMake config export) is recommended as it's more maintainable, handles transitive dependencies automatically, and follows modern CMake best practices.