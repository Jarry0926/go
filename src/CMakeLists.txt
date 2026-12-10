add_library(go_objs OBJECT
    "${CMAKE_CURRENT_SOURCE_DIR}/main.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/board.c"
)

add_executable(go "${CMAKE_CURRENT_SOURCE_DIR}/main.c")

target_link_libraries(go PRIVATE go_objs)

