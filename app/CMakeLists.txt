include(${CMAKE_SOURCE_DIR}/core/donut/compileshaders.cmake)

file(GLOB sources "src/*.cpp" "src/*.h")
file(GLOB shader_files "shaders/*.hlsl" "shaders/*.cfg")

set(project PhysicsEngine)

donut_compile_shaders_all_platforms(
    TARGET ${project}_shaders
    PROJECT_NAME "Physics Engine"
    CONFIG ${CMAKE_CURRENT_SOURCE_DIR}/shaders/shaders.cfg
    FOLDER "Physics Engine"
    OUTPUT_BASE ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/shaders/${project}
)

add_executable(${project} WIN32 ${sources} ${shader_files})
set_source_files_properties(${shader_files} PROPERTIES HEADER_FILE_ONLY TRUE)
source_group(TREE "${CMAKE_CURRENT_SOURCE_DIR}" FILES ${sources} ${shader_files})

target_link_libraries(${project} donut_app donut_engine)
target_include_directories(${project} PRIVATE src)

add_dependencies(${project} ${project}_shaders)
add_dependencies(${project} donut_shaders)

set_target_properties(${project} PROPERTIES
    VS_DEBUGGER_WORKING_DIRECTORY "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}"
)

if (MSVC)
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} /W3 /MP")
endif()