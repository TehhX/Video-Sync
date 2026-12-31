cmake_minimum_required(VERSION 3.28)

project(Video-Sync LANGUAGES C VERSION 0.0.0)

set (SRC
    local_player_controls
    main
    remote_control_client
    remote_control_host
)

list(TRANSFORM SRC APPEND ".c")
list(TRANSFORM SRC PREPEND "src/")

add_executable(${PROJECT_NAME} ${SRC})

target_compile_options(${PROJECT_NAME} PRIVATE "-Wall" "-Wextra" "-fsanitize=address" "-fsanitize=undefined")
target_link_options(${PROJECT_NAME} PRIVATE "-fsanitize=address" "-fsanitize=undefined")
