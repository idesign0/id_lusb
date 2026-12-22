cmake_minimum_required(VERSION 3.22)
project(lusb)

# Default to C++20
if(NOT CMAKE_CXX_STANDARD)
  set(CMAKE_CXX_STANDARD 20)
endif()

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

find_package(ament_cmake REQUIRED)
find_package(PkgConfig)
# IMPORTED_TARGET, because ${libusb_LIBRARIES} is just "usb-1.0": the -L that pkg-config
# reports alongside it is in ${libusb_LIBRARY_DIRS} and is lost, so the link fails wherever
# libusb is not in a default linker directory ("ld: library 'usb-1.0' not found").
# PkgConfig::libusb carries the include paths, library directories and flags together.
pkg_check_modules(libusb REQUIRED IMPORTED_TARGET libusb-1.0)

add_library(${PROJECT_NAME} SHARED
  src/UsbDevice.cpp
)
target_include_directories(${PROJECT_NAME} PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>
)
# PkgConfig::libusb is created by pkg_check_modules() in THIS project's scope only, so exporting it
# in lusb::lusb's link interface leaves consumers with
#   The link interface of target "lusb::lusb" contains: PkgConfig::libusb
#   but the target was not found
# which is how dataspeed_can_usb failed. ${libusb_LINK_LIBRARIES} holds absolute paths, which survive
# the export, and the include directories are passed on as well because include/lusb/UsbDevice.hpp
# uses libusb types in its own declarations.
target_link_libraries(${PROJECT_NAME}
  PUBLIC ${libusb_LINK_LIBRARIES}
)
target_include_directories(${PROJECT_NAME} SYSTEM PUBLIC
  ${libusb_INCLUDE_DIRS}
)
ament_export_targets(${PROJECT_NAME}_targets HAS_LIBRARY_TARGET)

add_executable(example
  src/example.cpp
)
target_include_directories(example PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>
)
target_link_libraries(example
  ${PROJECT_NAME}
)

#install(TARGETS example
#  DESTINATION lib/${PROJECT_NAME}
#)
install(
  TARGETS ${PROJECT_NAME}
  EXPORT ${PROJECT_NAME}_targets
  LIBRARY DESTINATION lib
  ARCHIVE DESTINATION lib
  RUNTIME DESTINATION bin
)
install(DIRECTORY include/${PROJECT_NAME}/
  DESTINATION include/${PROJECT_NAME}
)

ament_export_include_directories(include)
ament_export_libraries(${PROJECT_NAME})
ament_package()