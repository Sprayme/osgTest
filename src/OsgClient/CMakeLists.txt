set(PRJ_NAME OsgClient)

PROJECT(OsgClient)

set (-DOSG_NOTIFY_LEVEL=DEBUG)

set(third_library "${CMAKE_SOURCE_DIR}/lib")
set(third_include "${CMAKE_SOURCE_DIR}/include")

include_directories(${third_include}/osg)
include_directories(${third_include}/GL)
include_directories(${CMAKE_SOURCE_DIR}/third/osg)

message(status 111111)
message(status ${third_include})

FILE(GLOB SRC_FILE "${CMAKE_CURRENT_SOURCE_DIR}/*.h" "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp")

add_executable(${PRJ_NAME} ${SRC_FILE})

target_link_libraries(${PRJ_NAME} ${third_library}/osg/osgd.lib)
target_link_libraries(${PRJ_NAME} ${third_library}/osg/osgViewerd.lib)
target_link_libraries(${PRJ_NAME} ${third_library}/osg/osgUtild.lib)
target_link_libraries(${PRJ_NAME} ${third_library}/osg/osgDBd.lib)

target_link_libraries(${PRJ_NAME} ${third_library}/gl/freeglutd.lib)
