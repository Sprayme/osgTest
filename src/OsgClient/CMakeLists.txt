set(PRJ_NAME OsgClient)

PROJECT(OsgClient)

set(osg_include "${CMAKE_SOURCE_DIR}/include/osg")
set(osg_lib "${CMAKE_SOURCE_DIR}/lib/osg")

include_directories(${osg_include})
include_directories(${osg_lib})
include_directories(${CMAKE_SOURCE_DIR}/third/osg)

FILE(GLOB SRC_FILE "${CMAKE_CURRENT_SOURCE_DIR}/*.h" "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp")

add_executable(${PRJ_NAME} ${SRC_FILE})

target_link_libraries(${PRJ_NAME} ${osg_lib}/osgd.lib)
target_link_libraries(${PRJ_NAME} ${osg_lib}/osgViewerd.lib)
target_link_libraries(${PRJ_NAME} ${osg_lib}/osgUtild.lib)