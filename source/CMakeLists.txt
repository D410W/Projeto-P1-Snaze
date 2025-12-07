#=== Puzzle Generator ===

set ( SRC_FOLDER "${CMAKE_SOURCE_DIR}/source" )
set ( HEADER_FOLDER "${CMAKE_SOURCE_DIR}/headers" )
set ( APP_NAME "snaze")

add_executable( ${APP_NAME} main.cpp
  ${SRC_FOLDER}/common.cpp
  ${SRC_FOLDER}/running.cpp
  ${SRC_FOLDER}/snake.cpp
  ${SRC_FOLDER}/player.cpp
  ${SRC_FOLDER}/simulation.cpp
  ${SRC_FOLDER}/maze.cpp
)
  
target_compile_features( ${APP_NAME}  PUBLIC cxx_std_20 )
target_compile_options( ${APP_NAME} PRIVATE -Wall -pedantic -g)
target_include_directories( ${APP_NAME} PRIVATE ${HEADER_FOLDER} )

# Define where the binary will be output to.
set_target_properties(${APP_NAME} PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}
)
