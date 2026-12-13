cmake_minimum_required(VERSION 3.15)

project(
  enot
  VERSION 1.0
  LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set (CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(SOURCES
  entrypoints/main.cpp

  src/configuration/traits.cpp
  src/configuration/arguments_manager.cpp

  src/printer.cpp
  src/source_manager.cpp
  src/diagnostic_manager.cpp
  
  src/runtime/lexer.cpp

  src/runtime/parser/parser.cpp
  src/runtime/parser/helpers.cpp
  src/runtime/parser/parsers/program.cpp
  src/runtime/parser/parsers/expression.cpp
  src/runtime/parser/parsers/statement.cpp
  src/runtime/parser/parsers/type.cpp
  
  src/runtime/nodes/node.cpp
  src/runtime/nodes/program.cpp
  src/runtime/nodes/expression.cpp
  src/runtime/nodes/statement.cpp
  src/runtime/nodes/type.cpp

  src/runtime/type_system/types.cpp
  src/runtime/type_system/helpers.cpp
  src/runtime/type_system/traits.cpp

  src/runtime/compiler/bytecode_builder.cpp
  src/runtime/compiler/type_caster.cpp 
  src/runtime/compiler/compiler.cpp

  src/runtime/semantic_analizer.cpp
  src/runtime/virtual_machine.cpp
  src/runtime/visitor.cpp
)

add_executable(enot ${SOURCES})

target_include_directories(enot PRIVATE
  ${CMAKE_CURRENT_SOURCE_DIR}/include
)

if(EMSCRIPTEN)
    set(
      CMAKE_INSTALL_PREFIX "${CMAKE_CURRENT_SOURCE_DIR}/playground"
      CACHE PATH "..." 
      FORCE
    )

    set_target_properties(enot PROPERTIES
        OUTPUT_NAME "enot-runtime"
        SUFFIX ".js"
    )

    target_link_options(enot PRIVATE
        "-sMODULARIZE=1"
        "-sEXPORT_ES6=1"
        "-sASSERTIONS=0"
        "-sFORCE_FILESYSTEM=1"
        "-fwasm-exceptions"
        "-sEXPORTED_RUNTIME_METHODS=['getExceptionMessage','callMain','FS']"
        "-sEXPORTED_FUNCTIONS=['_main']"
        "-sINVOKE_RUN=0"
        "-sEXIT_RUNTIME=0"
        "-sALLOW_MEMORY_GROWTH=1"
        -"sENVIRONMENT=web"
    )

    install(TARGETS enot RUNTIME DESTINATION "scripts/runtime")
    install(
      FILES "${CMAKE_CURRENT_BINARY_DIR}/enot-runtime.wasm" 
      DESTINATION "scripts/runtime"
    )
endif()