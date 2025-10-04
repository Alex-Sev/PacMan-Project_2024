set(PROJECT_TARGET_NAME PacMan)

add_custom_target(copy_assets
        ${CMAKE_COMMAND} -E copy assets ${CMAKE_SOURCE_DIR}/bin
)

add_executable(${PROJECT_TARGET_NAME} scene.cpp entities.cpp collision_map.cpp main.cpp)
