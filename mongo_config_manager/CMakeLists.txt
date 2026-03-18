cmake_minimum_required(VERSION 3.8)
project(mongo_config_manager)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# Find ROS 2 dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(mongo_interface REQUIRED)

# Find MongoDB C++ Driver dependencies
find_package(mongocxx REQUIRED)
find_package(bsoncxx REQUIRED)

include_directories(include/mongo_config_manager)

add_library(mongo_config_lib SHARED
  src/MongoConfigManager.cpp
  src/MongoConnectionManager.cpp
)

# 2. Specify where the headers are located for this library
target_include_directories(mongo_config_lib PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>
)

# 3. Link ROS 2 and MongoDB dependencies to the library
ament_target_dependencies(mongo_config_lib rclcpp mongo_interface)
target_link_libraries(mongo_config_lib mongo::mongocxx_shared mongo::bsoncxx_shared)

# 4. Export the library so other ROS 2 packages can find it
ament_export_targets(export_mongo_config_lib HAS_LIBRARY_TARGET)
ament_export_dependencies(rclcpp mongo_interface)

# 5. Install the library and headers
install(TARGETS mongo_config_lib
  EXPORT export_mongo_config_lib
  LIBRARY DESTINATION lib
  ARCHIVE DESTINATION lib
  RUNTIME DESTINATION bin
  INCLUDES DESTINATION include
)

install(DIRECTORY include/
  DESTINATION include
)

ament_package()