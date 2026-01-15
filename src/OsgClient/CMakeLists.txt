set(PRJ_NAME OsgClient)

PROJECT(OsgClient)

set(osg_include D:/osg/OpenSceneGraph-master/include)
set(osg_lib D:/osg/OpenSceneGraph-master/build_x64/lib)

include_directories(${osg_include})
include_directories(${osg_lib}/../include)
#link_directories(${osg_lib})

FILE(GLOB SRC_FILE "${CMAKE_CURRENT_SOURCE_DIR}/*.h" "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp")

add_executable(${PRJ_NAME} ${SRC_FILE})

target_link_libraries(${PRJ_NAME} ${osg_lib}/osgd.lib)
target_link_libraries(${PRJ_NAME} ${osg_lib}/osgViewerd.lib)
target_link_libraries(${PRJ_NAME} ${osg_lib}/osgUtild.lib)