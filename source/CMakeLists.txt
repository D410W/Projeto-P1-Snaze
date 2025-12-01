#=== Puzzle Generator ===

set ( SRC_FOLDER "${CMAKE_SOURCE_DIR}/source" )
set ( HEADER_FOLDER "${SRC_FOLDER}/headers" )
set ( APP_NAME "snaze")

add_executable( ${APP_NAME} main.cpp
  ${HEADER_FOLDER}/common.cpp
  ${HEADER_FOLDER}/running.cpp
  ${HEADER_FOLDER}/snake.cpp
  ${HEADER_FOLDER}/player.cpp
  ${HEADER_FOLDER}/simulation.cpp
  ${HEADER_FOLDER}/maze.cpp
)
  
target_compile_features( ${APP_NAME}  PUBLIC cxx_std_20 )
target_compile_options( ${APP_NAME} PRIVATE -Wall -pedantic -g)
target_include_directories( ${APP_NAME} PRIVATE ${HEADER_FOLDER} )

# Define where the binary will be output to.
set_target_properties(${APP_NAME} PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}
)
